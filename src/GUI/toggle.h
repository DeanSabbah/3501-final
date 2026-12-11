#pragma once

#include <ofxToggle.h>

class Toggle : public ofxToggle {
public:
	// Width needed to show the whole label next to the checkbox, measured with the gui font it's drawn with
	float getMinWidth() {
		return b.height + 2 * textPadding + getTextBoundingBox(getName(), 0, 0).getWidth() + 1;
	}

	// Base class only toggles when the checkbox itself is clicked
	bool mousePressed(ofMouseEventArgs& args) override {
		bGuiActive = isGuiDrawing() && b.inside(args);
		if(bGuiActive) value = !value;
		return bGuiActive;
	}

protected:
	void generateDraw() override {
		float inset = b.height * 0.1f;
		ofRectangle box(b.x + inset, b.y + inset, b.height - 2 * inset, b.height - 2 * inset);

		fg.clear();
		fg.setFilled(false);
		fg.setStrokeWidth(1);
		fg.setStrokeColor(ofColor::white);
		fg.rectangle(b);
		fg.rectRounded(box, 1);

		cross.clear(); // The "on" fill
		cross.setFilled(true);
		cross.setFillColor(ofColor::crimson);
		cross.rectRounded(box, 1);

		// Truncate to the space right of the checkbox
		float maxWidth = b.getWidth() - textPadding * 2 - b.height;
		std::string name;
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
		
		auto textBox = getTextBoundingBox(name, 0, 0);
		auto textX = b.getLeft() + b.height + textPadding;
        textMesh = getTextMesh(name, textX, getTextVCenteredInRect(b));
    }
};
