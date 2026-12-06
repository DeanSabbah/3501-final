#pragma once

#include <ofxGui.h>

// ofxButton only registers clicks inside its small checkbox square on the left.
// This variant treats the whole button rectangle as clickable.
class FullButton : public ofxButton {
public:
	bool mousePressed(ofMouseEventArgs& args) override {
		if (!isGuiDrawing() || !b.inside(args)) {
			bGuiActive = false;
			return false;
		}
		bGuiActive = true;
		value = !value;
		return true;
	}

	virtual void generateDraw() override {
	bg.clear();
	bg.setFilled(false);
	bg.rectangle(b);

	fg.clear();
	fg.setFilled(false);
	fg.setStrokeWidth(1);
	fg.setStrokeColor(thisFillColor);
	fg.rectangle(b.getPosition(), b.getWidth(), b.getHeight());

	cross.clear();
	cross.setStrokeColor(thisTextColor);
	cross.setStrokeWidth(2);
	cross.setFilled(false);
	cross.rectangle(b.getPosition(), b.getWidth(), b.getHeight());
	
	// Truncate to the space available between the paddings
	std::string name;
	float maxWidth = b.getWidth() - 2 * textPadding;
	if(getTextBoundingBox(getName(), 0, 0).getWidth() > maxWidth){
		for(auto c: ofUTF8Iterator(getName())){
			auto next = name;
			ofUTF8Append(next, c);
			if(getTextBoundingBox(next, 0, 0).getWidth() > maxWidth){
				break;
			}else{
				name = next;
			}
		}
	}else{
		name = getName();
	}

	// Shift left by half the text width so the text is centered in the box
	auto textBox = getTextBoundingBox(name, 0, 0);
	auto textX = b.getCenter().x - textBox.getWidth() / 2.0f - textBox.x;

	textMesh = getTextMesh(name, textX, getTextVCenteredInRect(b));
	}
};
