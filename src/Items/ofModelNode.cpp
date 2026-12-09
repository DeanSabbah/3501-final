#include "Items/ofModelNode.h"

void ofModelNode::update(float deltaTime) {
    ofxAssimpModelLoader::update();
}

void ofModelNode::draw() const {
    ofPushMatrix();
    ofMultMatrix(getGlobalTransformMatrix());
    const_cast<ofModelNode*>(this)->drawFaces();
    ofPopMatrix();
}
