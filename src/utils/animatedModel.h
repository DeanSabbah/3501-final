#pragma once

#include <ofMain.h>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>

#include "Items/ofModelNode.h"
#include "utils/ofLogModule.h"

// An ofxAssimpModelLoader that can borrow animations from other files sharing the same skeleton
// (e.g. several Mixamo exports of one character). Only the base model is uploaded to the GPU / drawn;
// the extra files are parsed by Assimp just to keep their aiAnimation data alive.
//
// Usage:
//   AnimatedModel oldMan;
//   oldMan.load("models/OldMan/Old Man Idle.fbx");
//   int sleep   = oldMan.addAnimationsFrom("models/OldMan/Sleeping Idle.fbx");
//   int getUp   = oldMan.addAnimationsFrom("models/OldMan/Getting Up.fbx");
//   oldMan.playOnly(sleep, OF_LOOP_NORMAL);
//   ... each frame: oldMan.update(); oldMan.drawFaces();
class AnimatedModel : public ofModelNode, private ofLogModule {
public:
    // Loads every animation in `path` and appends it to this model's animation list.
    // Returns the index of the first animation added (use with getAnimation / playOnly), or -1 on failure.
    // Call after load().
    AnimatedModel() : ofLogModule("AnimatedModel") {}

    int addAnimationsFrom(const std::string& path) {
        if (!scene) {
            LOG_ERROR << "addAnimationsFrom(): load() the base model first";
            return -1;
        }

        auto importer = std::make_unique<Assimp::Importer>();
        // ConvertToLeftHanded must match the base model's import, since it also flips keyframe data.
        // Skip mesh/material work entirely: we only want the animation channels.
        importer->SetPropertyInteger(AI_CONFIG_PP_RVC_FLAGS,
            aiComponent_NORMALS | aiComponent_TANGENTS_AND_BITANGENTS | aiComponent_COLORS |
            aiComponent_TEXCOORDS | aiComponent_TEXTURES | aiComponent_MATERIALS |
            aiComponent_LIGHTS | aiComponent_CAMERAS);
        const aiScene* animScene = importer->ReadFile(ofToDataPath(path),
            aiProcess_ConvertToLeftHanded | aiProcess_RemoveComponent);

        if (!animScene || animScene->mNumAnimations == 0) {
            LOG_ERROR << "addAnimationsFrom(): no animations in " << path
                                        << " (" << importer->GetErrorString() << ")";
            return -1;
        }

        int firstIndex = static_cast<int>(animations.size());
        for (unsigned int i = 0; i < animScene->mNumAnimations; i++) {
            // Key point: the animation data comes from animScene, but it drives the nodes of OUR scene.
            animations.push_back(ofxAssimpAnimation(scene, animScene->mAnimations[i]));
        }
        animSources.push_back(std::move(importer)); // keeps animScene (and its aiAnimations) alive
        return firstIndex;
    }

    // Stops every animation, then plays only the given one.
    void playOnly(int index, ofLoopType loop = OF_LOOP_NORMAL) {
        stopAllAnimations();
        auto& anim = getAnimation(index);
        anim.setLoopState(loop);
        anim.setPosition(0);
        anim.play();
    }

private:
    std::vector<std::unique_ptr<Assimp::Importer>> animSources;
};
