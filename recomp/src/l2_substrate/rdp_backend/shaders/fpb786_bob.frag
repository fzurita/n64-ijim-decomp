// fpb786_bob.frag — Parity-aware BOB deinterlace blit fragment.
// Compiles with -DBOB_H={480,576} -DBOB_P={0,1}.
// Consumes tcoord from the upstream fullscreen-triangle vertex shader.
#version 450

layout(location = 0) in vec2 tcoord;
layout(set = 0, binding = 0) uniform sampler2D scanout_img;
layout(location = 0) out vec4 hdr_output;

void main()
{
    int r = clamp(int(floor(tcoord.y * float(BOB_H))), 0, BOB_H - 1);
    int rs = ((r & 1) == BOB_P) ? r : (r ^ 1);
    // Sample the exact vertical texel center of fresh row rs so scaled/resized
    // viewports with NearestClamp can never snap a boundary tcoord.y into an
    // absent (black) scanline on either fresh or bobbed rows.
    float ys = (float(rs) + 0.5) / float(BOB_H);
    hdr_output = textureLod(scanout_img, vec2(tcoord.x, ys), 0.0);
}
