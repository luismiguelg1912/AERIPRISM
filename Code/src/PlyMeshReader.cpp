#include "internal/PlyMeshReader.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>

namespace aeriprism {
namespace {

enum class Format { ascii, littleEndian, bigEndian };
enum class Kind { signedInteger, unsignedInteger, floatingPoint };

struct Type {
    Kind kind;
    unsigned bytes;
};

struct Property {
    std::string name;
    Type value;
    std::optional<Type> count;
};

struct Element {
    std::string name;
    std::size_t count;
    std::vector<Property> properties;
};

Type parseType(const std::string& name) {
    if (name == "char" || name == "int8") return {Kind::signedInteger, 1};
    if (name == "short" || name == "int16") return {Kind::signedInteger, 2};
    if (name == "int" || name == "int32") return {Kind::signedInteger, 4};
    if (name == "uchar" || name == "uint8") return {Kind::unsignedInteger, 1};
    if (name == "ushort" || name == "uint16") return {Kind::unsignedInteger, 2};
    if (name == "uint" || name == "uint32") return {Kind::unsignedInteger, 4};
    if (name == "float" || name == "float32") return {Kind::floatingPoint, 4};
    if (name == "double" || name == "float64") return {Kind::floatingPoint, 8};
    throw std::runtime_error("unsupported scalar type: " + name);
}

Format readFormat(std::istream& input) {
    std::string line;
    if (!std::getline(input, line) || (line != "ply" && line != "ply\r")) {
        throw std::runtime_error("missing PLY signature");
    }
    std::getline(input, line);
    std::istringstream formatLine(line);
    std::string keyword, encoding, version;
    if (!(formatLine >> keyword >> encoding >> version) ||
        keyword != "format" || version != "1.0") {
        throw std::runtime_error("expected a PLY 1.0 format declaration");
    }
    if (encoding == "ascii") return Format::ascii;
    if (encoding == "binary_little_endian") return Format::littleEndian;
    if (encoding == "binary_big_endian") return Format::bigEndian;
    throw std::runtime_error("unsupported PLY encoding: " + encoding);
}

std::vector<Element> readElements(std::istream& input) {
    std::vector<Element> elements;
    for (std::string line; std::getline(input, line);) {
        std::istringstream row(line);
        std::string keyword;
        row >> keyword;
        if (keyword.empty() || keyword == "comment" || keyword == "obj_info") continue;
        if (keyword == "end_header") return elements;

        if (keyword == "element") {
            std::string name;
            unsigned long long count;
            if (!(row >> name) || (row >> std::ws).peek() == '-' ||
                !(row >> count) || count > std::numeric_limits<std::uint32_t>::max()) {
                throw std::runtime_error("invalid element declaration");
            }
            if (std::any_of(elements.begin(), elements.end(), [&](const Element& element) {
                    return element.name == name;
                })) {
                throw std::runtime_error("duplicate element: " + name);
            }
            elements.push_back({name, static_cast<std::size_t>(count), {}});
        } else if (keyword == "property" && !elements.empty()) {
            std::string type, name;
            row >> type;
            std::optional<Type> count;
            if (type == "list") {
                std::string countType;
                row >> countType >> type;
                count = parseType(countType);
                if (count->kind == Kind::floatingPoint) {
                    throw std::runtime_error("list count must be an integer");
                }
            }
            if (!(row >> name)) throw std::runtime_error("property name is missing");
            auto& properties = elements.back().properties;
            if (std::any_of(properties.begin(), properties.end(), [&](const Property& property) {
                    return property.name == name;
                })) {
                throw std::runtime_error("duplicate property: " + name);
            }
            properties.push_back({name, parseType(type), count});
        } else {
            throw std::runtime_error("invalid header directive: " + keyword);
        }
    }
    throw std::runtime_error("missing end_header");
}

template<class Float, class Bits>
Float decodeFloat(Bits bits) {
    static_assert(sizeof(Float) == sizeof(Bits) && std::numeric_limits<Float>::is_iec559);
    Float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

double readScalar(std::istream& input, Format format, Type type) {
    if (format == Format::ascii) {
        double value;
        if (!(input >> value)) throw std::runtime_error("invalid or missing ASCII scalar");
        if (type.kind == Kind::floatingPoint) {
            if (type.bytes == 8) return value;
            if (std::abs(value) <= std::numeric_limits<float>::max()) {
                return static_cast<float>(value);
            }
        } else {
            const int magnitudeBits = 8 * type.bytes - (type.kind == Kind::signedInteger);
            const double limit = std::ldexp(1.0, magnitudeBits);
            const double minimum = type.kind == Kind::signedInteger ? -limit : 0;
            if (value >= minimum && value < limit && std::trunc(value) == value) return value;
        }
        throw std::runtime_error("ASCII scalar outside its declared type");
    }

    unsigned char bytes[8];
    if (!input.read(reinterpret_cast<char*>(bytes), type.bytes)) {
        throw std::runtime_error("truncated binary data");
    }
    std::uint64_t bits = 0;
    for (unsigned i = 0; i < type.bytes; ++i) {
        const unsigned byte = format == Format::littleEndian ? type.bytes - i - 1 : i;
        bits = (bits << 8) | bytes[byte];
    }
    if (type.kind == Kind::floatingPoint) {
        if (type.bytes == 4) return decodeFloat<float>(static_cast<std::uint32_t>(bits));
        return decodeFloat<double>(bits);
    }
    const auto range = std::uint64_t{1} << (8 * type.bytes);
    if (type.kind == Kind::signedInteger && bits >= range / 2) {
        return -static_cast<double>(range - bits);
    }
    return static_cast<double>(bits);
}

std::size_t readCount(std::istream& input, Format format, Type type) {
    const double count = readScalar(input, format, type);
    if (count < 0) throw std::runtime_error("negative list length");
    return static_cast<std::size_t>(count);
}

void discardProperty(std::istream& input, Format format, const Property& property) {
    const auto count = property.count ? readCount(input, format, *property.count) : 1;
    for (std::size_t i = 0; i < count; ++i) readScalar(input, format, property.value);
}

using Columns = std::array<std::size_t, 3>;
constexpr auto missing = std::numeric_limits<std::size_t>::max();

std::optional<Columns> vertexColumns(const Element& element,
                                     const std::array<std::string, 3>& names) {
    Columns columns{missing, missing, missing};
    for (std::size_t i = 0; i < element.properties.size(); ++i) {
        const auto& property = element.properties[i];
        for (std::size_t axis = 0; axis < names.size(); ++axis) {
            if (property.name == names[axis]) {
                if (property.count) throw std::runtime_error("vertex attribute must be scalar");
                columns[axis] = i;
            }
        }
    }
    const auto absent = std::count(columns.begin(), columns.end(), missing);
    if (absent == 3) return std::nullopt;
    if (absent != 0) throw std::runtime_error("incomplete vertex attribute group");
    return columns;
}

SurfaceModel::Point readTuple(const std::vector<double>& values, const Columns& columns) {
    SurfaceModel::Point point{values[columns[0]], values[columns[1]], values[columns[2]]};
    if (!std::all_of(point.begin(), point.end(), [](double value) { return std::isfinite(value); })) {
        throw std::runtime_error("vertex attributes must be finite");
    }
    return point;
}

void readVertices(std::istream& input, Format format, const Element& element,
                  SurfaceModel::VertexCloud& vertices) {
    const auto positions = vertexColumns(element, {"x", "y", "z"});
    const auto normals = vertexColumns(element, {"nx", "ny", "nz"});
    const auto colors = vertexColumns(element, {"red", "green", "blue"});
    if (!positions) throw std::runtime_error("missing vertex positions");

    std::vector<double> values(element.properties.size());
    for (std::size_t i = 0; i < element.count; ++i) {
        for (std::size_t j = 0; j < values.size(); ++j) {
            const auto& property = element.properties[j];
            if (property.count) {
                discardProperty(input, format, property);
            } else {
                values[j] = readScalar(input, format, property.value);
            }
        }
        vertices.positions.push_back(readTuple(values, *positions));
        if (normals) vertices.normals.push_back(readTuple(values, *normals));
        if (colors) {
            const auto rgb = readTuple(values, *colors);
            SurfaceModel::Color color;
            for (std::size_t channel = 0; channel < rgb.size(); ++channel) {
                if (rgb[channel] < 0 || rgb[channel] > 255 || std::trunc(rgb[channel]) != rgb[channel]) {
                    throw std::runtime_error("vertex RGB value is not an integer in [0, 255]");
                }
                color[channel] = static_cast<std::uint8_t>(rgb[channel]);
            }
            vertices.colors.push_back(color);
        }
    }
}

void readFaces(std::istream& input, Format format, const Element& element,
               std::size_t vertexCount, std::vector<SurfaceModel::Triangle>& faces) {
    const auto indices = std::find_if(element.properties.begin(), element.properties.end(),
        [](const Property& property) {
            return property.name == "vertex_indices" || property.name == "vertex_index";
        });
    if (indices == element.properties.end() || !indices->count ||
        indices->value.kind == Kind::floatingPoint) {
        throw std::runtime_error("expected a list of integer vertex indices");
    }

    for (std::size_t i = 0; i < element.count; ++i) {
        SurfaceModel::Triangle triangle;
        for (auto property = element.properties.begin(); property != element.properties.end(); ++property) {
            if (property != indices) {
                discardProperty(input, format, *property);
                continue;
            }
            if (readCount(input, format, *property->count) != triangle.size()) {
                throw std::runtime_error("face " + std::to_string(i) + " is not a triangle");
            }
            for (auto& index : triangle) {
                const double value = readScalar(input, format, property->value);
                if (value < 0 || value >= vertexCount) {
                    throw std::runtime_error("face " + std::to_string(i) + " has an invalid vertex index");
                }
                index = static_cast<std::size_t>(value);
            }
        }
        faces.push_back(triangle);
    }
}

} // namespace

SurfaceModel::Mesh readPlyMesh(const std::filesystem::path& path) {
    try {
        std::ifstream input(path, std::ios::binary);
        if (!input) throw std::runtime_error("cannot open file");
        input.imbue(std::locale::classic());
        const auto format = readFormat(input);
        const auto elements = readElements(input);
        const auto vertex = std::find_if(elements.begin(), elements.end(),
            [](const Element& element) { return element.name == "vertex"; });
        if (vertex == elements.end() || vertex->count == 0) {
            throw std::runtime_error("mesh has no vertices");
        }

        SurfaceModel::Mesh mesh;
        for (const auto& element : elements) {
            if (element.name == "vertex") {
                readVertices(input, format, element, mesh.vertices);
            } else if (element.name == "face") {
                readFaces(input, format, element, vertex->count, mesh.triangles);
            } else {
                for (std::size_t i = 0; i < element.count; ++i) {
                    for (const auto& property : element.properties) {
                        discardProperty(input, format, property);
                    }
                }
            }
        }
        if (mesh.triangles.empty()) throw std::runtime_error("mesh has no triangles");
        return mesh;
    } catch (const std::runtime_error& error) {
        throw std::runtime_error("PLY " + path.string() + ": " + error.what());
    }
}

} // namespace aeriprism
