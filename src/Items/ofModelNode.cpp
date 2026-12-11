#include "Items/ofModelNode.h"
#include <glm/gtc/type_ptr.hpp>

// aiMatrix4x4 is row-major, glm is column-major
static glm::mat4 aiToGlm(const aiMatrix4x4& m) { return glm::transpose(glm::make_mat4(&m.a1)); }
static aiMatrix4x4 glmToAi(const glm::mat4& m) {
    glm::mat4 t = glm::transpose(m);
    aiMatrix4x4 r;
    std::memcpy(&r.a1, glm::value_ptr(t), sizeof(float) * 16);
    return r;
}

void ofModelNode::update(float deltaTime) {
    lookWeight = ofClamp(lookWeight + (looking ? 1 : -1) * lookSpeed * deltaTime, 0, 1);

    if(!lookBone || lookWeight <= 0 || !scene) {
        ofxAssimpModelLoader::update();
        return;
    }

    // Same as ofxAssimpModelLoader::update(), with the look applied between animating and skinning
    updateAnimations();
    aiMatrix4x4 animated = lookBone->mTransformation;
    applyLook();
    updateMeshes(scene->mRootNode, glm::mat4());
    if(hasAnimations()) {
        updateBones();
        updateGLResources();
    }
    // Restore so the offset never accumulates if the animation doesn't rewrite the bone
    lookBone->mTransformation = animated;
}

bool ofModelNode::setLookBone(const std::string& boneName, const glm::vec3& forward) {
    lookBone = scene ? scene->mRootNode->FindNode(boneName.c_str()) : nullptr;
    lookForward = glm::normalize(forward);
    return lookBone != nullptr;
}

void ofModelNode::applyLook() {
    glm::mat4 parentGlobal(1.0f);
    for(aiNode* n = lookBone->mParent; n; n = n->mParent)
        parentGlobal = aiToGlm(n->mTransformation) * parentGlobal;
    glm::mat4 boneGlobal = parentGlobal * aiToGlm(lookBone->mTransformation);
    glm::vec3 bonePos = boneGlobal[3];

    glm::vec3 target = glm::inverse(getGlobalTransformMatrix() * getModelMatrix()) * glm::vec4(lookTarget, 1.0f);
    glm::vec3 dir = glm::normalize(target - bonePos);

    glm::vec3 axis = glm::cross(lookForward, dir);
    if(glm::length(axis) < 1e-4f) return;
    float angle = std::acos(glm::clamp(glm::dot(lookForward, dir), -1.0f, 1.0f));
    angle *= lookWeight;

    // Rotate the bone about its own pivot in model space, then convert back to parent-local
    glm::mat4 rot = glm::translate(glm::mat4(1.0f), bonePos)
                  * glm::rotate(glm::mat4(1.0f), angle, glm::normalize(axis))
                  * glm::translate(glm::mat4(1.0f), -bonePos);
    lookBone->mTransformation = glmToAi(glm::inverse(parentGlobal) * rot * boneGlobal);
}

void ofModelNode::draw() const {
    ofPushMatrix();
    ofMultMatrix(getGlobalTransformMatrix());
    const_cast<ofModelNode*>(this)->drawFaces();
    ofPopMatrix();
}
