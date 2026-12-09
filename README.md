<!--
SPDX-FileCopyrightText: 2026 Simon Gene Gottlieb
SPDX-License-Identifier: CC0-1.0
-->
# fon — flattens objects neatly

A header-only C++20 library that serializes C++ objects to **binary**, **JSON** (jsoncpp)
and **YAML** (yaml-cpp) and back, with a single description of each type.

```cpp
#include <fon/json.h>
#include <fon/yaml.h>
#include <fon/binary.h>
#include <fon/std/all.h> // support for std containers, optional, variant, chrono, ...

struct Point { int32_t x{}; int32_t y{}; };   // aggregates work without any code
struct Shape {
    std::string        name;
    std::vector<Point> pts;
    Point*             anchor{};              // raw pointers into the same object
};

auto s = Shape{"tri", {{1, 2}, {3, 4}}};
s.anchor = &s.pts[1];

Json::Value          j = fon::json::serialize(s);
YAML::Node           y = fon::yaml::serialize(s);
std::vector<std::byte> b = fon::binary::serialize(s);

auto s2 = fon::json::deserialize<Shape>(j);   // s2.anchor == &s2.pts[1]
```

`fon::json::serialize(s)` produces:

```json
{ "name" : "tri", "pts" : [ { "x" : 1, "y" : 2 }, { "x" : 3, "y" : 4 } ], "anchor" : "/pts/1" }
```

## Using it with CMake

The library target is `fon::fon`. With [CPM](https://github.com/cpm-cmake/CPM.cmake):

```cmake
CPMAddPackage("gh:SGSSGene/flattensObjectsNeatly@1.1.2")
target_link_libraries(myapp PRIVATE fon::fon)
```

This README describes the current `main` branch. Some of the behavior below (e.g. strict keys
by default, the type and `null` checks, loading in place) is newer than the latest release,
v1.1.2.

It depends on [boost-ext/reflect](https://github.com/boost-ext/reflect), jsoncpp and yaml-cpp,
which are fetched automatically. Tests and the example are built when fon is the top-level
project (`FON_BUILD_TEST`, `FON_BUILD_DEMO`).

## Describing types

fon finds out how to visit a type in this order:

1. **`proxy<T>` specialization:** for types you cannot change, see below.
2. **Static `reflect` member:** lists the members and their keys explicitly:

   ```cpp
   struct Config {
       int32_t     port{};
       std::string host;
       static void reflect(auto& visitor, auto& self) {
           visitor["port"] % self.port;
           visitor["host"] % self.host;
       }
   };
   ```

   `self` is `Config&` while loading and `Config const&` while saving. One function covers
   both directions.
3. **Aggregates:** structs without a `reflect` member are visited member by member, using
   the member names as keys (via boost-ext/reflect).

### Proxies for foreign types

A `proxy` has two `reflect` overloads. The non-const one is used for loading, the
const one for saving. A proxy may also convert the value to another representation, as the
`std::filesystem::path` proxy does:

```cpp
template <>
struct fon::proxy<Celsius> {
    static void reflect(auto& visitor, auto& self) {        // load
        double v; visitor % v; self = Celsius{v};
    }
    static void reflect(auto& visitor, auto const& self) {  // save
        double v = self.value(); visitor % v;
    }
};
```

Containers are described with `fon::List{init, each}` and `fon::Map{init, each}`. See
`src/fon/std/*.h` for examples. Time points of a clock in the clock's own unit (e.g.
`std::chrono::system_clock::time_point`, whose unit differs between standard libraries) are
stored as 64-bit nanoseconds since the clock's epoch; note that `steady_clock`'s epoch is
usually the last boot. Enums are stored as their underlying integer; they need a fixed
underlying type (`enum class E`, or `enum E : int`), since loading any other value into an
enum without one is undefined behavior.

### Construction while loading

Loaded objects are created with a constructor taking `fon::ctor` if the type has one,
otherwise they are value-initialized. This allows loading types that have no default
constructor:

```cpp
struct Handle {
    explicit Handle(fon::ctor) {}   // used by fon only
    Handle(int fd);                 // used by everyone else
    ...
};
```

## Raw pointers

Raw pointers are stored as the path of the object they point to (e.g. `"/pts/1"`) and
restored to point into the loaded object. They must therefore point to something inside the
object being saved:

- Keys in a path are escaped like JSON Pointer (`~` as `~0`, `/` as `~1`), so a map key
  containing `/` can't be confused with a nested key.
- `nullptr` round-trips in all formats.
- Saving a pointer to an object outside the saved data throws `std::runtime_error`.
- Loading a path that does not exist in the loaded object throws `std::runtime_error`.
- `deserialize<T>(input)` returns the loaded object by value. Pointers to members of the object
  itself (not to elements of its containers) only stay valid if the compiler elides that
  copy. Load in place with `deserialize(input, out)` to be safe:

  ```cpp
  auto s2 = Shape{};
  fon::json::deserialize(j, s2);   // pointers may also point to members of s2 itself
  ```

  If loading in place throws, `out` is left partially loaded: some members have new values,
  others old ones, and raw pointers in it may hold invalid values. It can be destroyed or
  assigned, but should not be used otherwise.

  Small trivially copyable types are always copied (returned in registers), for them
  `deserialize<T>(input)` throws `std::runtime_error` if such a pointer is loaded.

Owning pointers (`std::unique_ptr`) store the pointed-to object itself.

## Formats and their guarantees

- **JSON / YAML:**
  - Struct members and map entries are matched by key, so their order does not matter.
  - Struct keys missing from the input and keys unknown to the struct are errors. Pass
    `fon::keys::lenient` to keep the default value for missing keys and ignore unknown
    ones, e.g. to read data written by an older or newer version of a struct:
    `fon::json::deserialize<Config>(json, fon::keys::lenient)`.
  - Values must have the matching type: in JSON, `2.7` does not load into an integer and `12`
    not into a string. YAML scalars are untyped, so there `12` is a valid string, but `2.7` is
    still not an integer. `null` loads neither into a number nor into a string (JSON: in strict
    mode only); it still means "no value" for `std::optional`, containers and pointers.
  - Integers are range-checked. 128-bit integers are stored as decimal strings.
  - In JSON, NaN and infinities are stored as the strings `"NaN"`, `"Infinity"` and
    `"-Infinity"`, since JSON numbers cannot represent them.
  - Duplicate keys in JSON are resolved by jsoncpp's reader, which keeps only the last value
    before fon sees the document; to reject them, parse with `builder["rejectDupKeys"] = true`.
  - JSON text is UTF-8: jsoncpp's writer replaces invalid UTF-8 in strings with U+FFFD by
    default. Strings holding arbitrary bytes (or `std::filesystem::path` with non-UTF-8 file
    names on POSIX) only survive a round trip through text if written with
    `builder["emitUTF8"] = true`, which writes the bytes unchanged; YAML and binary keep them.
- **Binary:**
  - Values are stored in little-endian byte order, sizes as 64-bit integers, so buffers can
    be exchanged between 32/64-bit and little/big-endian machines. Use fixed-width types
    (`int32_t`, not `long`) for portable data. `long double` is rejected at compile time (also in JSON), since
    its size and format differ between platforms.
  - Struct members must appear in the same order as they were saved; there is no versioning.
  - Truncated or corrupted input throws `std::runtime_error` and never reads out of bounds.
    Exception: the size of a container whose elements are stored as zero bytes (e.g. empty
    structs) cannot be checked against the input, a corrupted size can exhaust memory.
  - Nesting is limited to `fon::binary::maxNestingDepth` (1024) nested values, about 340
    levels of a recursive type, so deeply nested input throws instead of overflowing the stack.
    Pass a different limit as last argument, e.g.
    `fon::binary::deserialize<T>(buffer, fon::binary::depth_limit{4096})`; a higher limit
    needs a correspondingly larger stack.

Saving checks no nesting depth, but loading deeply nested data (e.g. a long linked list
made of `std::unique_ptr`) is limited in every format. A list of `struct Node { int32_t v;
std::unique_ptr<Node> next; }` loads up to about 340 nodes from binary, but JSON text only
up to about 125 nodes (jsoncpp's reader: `builder["stackLimit"]`, default 1000) and YAML
text about 240 nodes (fixed in yaml-cpp's parser). Store long sequences in a container
instead.

## Errors

Loading errors throw exceptions derived from `std::runtime_error` and name the failing
location, for example:

```
error reading json at "/pts/0/x": expected an integer (offset 36)
```

## License

The library headers in `src/fon` are licensed under **AGPL-3.0-or-later**. Any program
using fon is therefore subject to the AGPL. Tests, examples and build files are
**CC0-1.0**. `cmake/CPM.cmake` is MIT. The license texts are in `LICENSES/`.
