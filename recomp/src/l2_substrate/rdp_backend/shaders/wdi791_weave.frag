// wdi791_weave.frag — WEAVE (full-resolution temporal deinterlace) blit fragment.
// Compiles with -DWEAVE_H={480,576} -DWEAVE_P={0,1}.
// Consumes tcoord from the upstream fullscreen-triangle vertex shader.
// binding 0 = THIS field's scanout image; binding 1 = PRIOR field's scanout image.
#version 450

layout(location = 0) in vec2 tcoord;
layout(set = 0, binding = 0) uniform sampler2D scanout_img;
layout(set = 0, binding = 1) uniform sampler2D prior_field_img;
layout(location = 0) out vec4 hdr_output;

void main()
{
    int r = clamp(int(floor(tcoord.y * float(WEAVE_H))), 0, WEAVE_H - 1);
    int rp = r ^ 1;
    // Sample the exact vertical texel center of row rp instead of shifting
    // tcoord.y by (rp - r) / WEAVE_H. Under non-1:1 resized viewports with
    // NearestClamp, tcoord.y can land within 1 ULP or GPU 8-bit sub-texel
    // rounding (1/256) of a texel boundary, snapping into the wrong-parity
    // (absent, black) scanline across the entire horizontal row.
    float ys = (float(rp) + 0.5) / float(WEAVE_H);
    vec2 uv = vec2(tcoord.x, ys);
    if ((r & 1) == WEAVE_P)
        hdr_output = textureLod(prior_field_img, uv, 0.0);
    else
        hdr_output = textureLod(scanout_img, uv, 0.0);
}
