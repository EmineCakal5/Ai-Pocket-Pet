// Pixel geometry for a symmetric face. The right eye mirrors the left.
#pragma once

struct FaceFrame {
    float centerX, centerY, scale;  // Pixels per design unit on a 240-unit canvas.
    float eyeOffset, eyeY, eyeRadiusX, eyeRadiusY, eyeTilt;
    float lidArc, mouthY, mouthHalfWidth, mouthCurve, mouthOpening;
    float blush, hearts, heartY;  // Blush and hearts are opacity values in [0, 1].
};

class FaceRenderer {
public:
    virtual ~FaceRenderer() = default;
    virtual void draw(const FaceFrame& frame) = 0;
};
