#include <ofMain.h>

// Opening in wall-local coordinates: u = distance along the wall, y = height
struct Opening { float u0, u1, y0, y1; };

class GridHelper {
    public:
    // Uniform grid lines plus extra lines at the opening edges, so the cutout is exact
    static std::vector<float> buildAxis(float span, int cells, std::initializer_list<float> cuts = {}) {
        std::vector<float> a;
        a.reserve(cells + 1 + cuts.size());
        for (int i = 0; i <= cells; ++i) a.push_back(span * i / cells);

        const float eps = 1e-4f;
        for (float c : cuts) {
            if (c > eps && c < span - eps) a.push_back(c);
        }
        std::sort(a.begin(), a.end());
        a.erase(std::unique(a.begin(), a.end(),
                [eps](float x, float y) { return std::abs(x - y) < eps; }), a.end());
        return a;
    }

    // Emits a (us.size() x vs.size()) vertex grid and two triangles per cell,
    // skipping cells whose centre lies inside `hole`.
    static void addGrid(ofMesh& mesh,
             const glm::vec3& origin, const glm::vec3& uDir, const glm::vec3& vDir,
             const glm::vec3& normal,
             const std::vector<float>& us, const std::vector<float>& vs,
             const glm::vec2& uvMax, bool flipV, const Opening* hole = nullptr) {
        const int nu = static_cast<int>(us.size());
        const int nv = static_cast<int>(vs.size());
        const float uSpan = us.back();
        const float vSpan = vs.back();
        const ofIndexType base = static_cast<ofIndexType>(mesh.getNumVertices());

        // Make triangles counter-clockwise when viewed from the side the normal points to
        const bool flipWinding = glm::dot(glm::cross(uDir, vDir), normal) < 0.0f;

        for (int j = 0; j < nv; ++j) {
            for (int i = 0; i < nu; ++i) {
                mesh.addVertex(origin + uDir * us[i] + vDir * vs[j]);
                mesh.addNormal(normal);

                float tu = us[i] / uSpan;
                float tv = vs[j] / vSpan;
                if (flipV) tv = 1.0f - tv;
                mesh.addTexCoord(glm::vec2(tu * uvMax.x, tv * uvMax.y));
            }
        }

        for (int j = 0; j < nv - 1; ++j) {
            for (int i = 0; i < nu - 1; ++i) {
                if (hole) {
                    const float cu = 0.5f * (us[i] + us[i + 1]);
                    const float cv = 0.5f * (vs[j] + vs[j + 1]);
                    if (cu > hole->u0 && cu < hole->u1 && cv > hole->y0 && cv < hole->y1) continue;
                }
                const ofIndexType a = base + j * nu + i;
                const ofIndexType b = a + 1;
                const ofIndexType c = a + nu;
                const ofIndexType d = c + 1;
                if (flipWinding) {
                    mesh.addTriangle(a, d, b);
                    mesh.addTriangle(a, c, d);
                } else {
                    mesh.addTriangle(a, b, d);
                    mesh.addTriangle(a, d, c);
                }
            }
        }
    }
};