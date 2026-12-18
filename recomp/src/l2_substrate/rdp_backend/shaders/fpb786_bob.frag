// fpb786_bob.frag — Parity-aware linear BOB deinterlace blit fragment.
// Compiles with -DBOB_H={480,576} -DBOB_P={0,1}.
// Consumes tcoord from the upstream fullscreen-triangle vertex shader.
#version 450

layout(location = 0) in vec2 tcoord;
layout(set = 0, binding = 0) uniform sampler2D scanout_img;
layout(location = 0) out vec4 hdr_output;

float row_v(int row)
{
    return (float(row) + 0.5) / float(BOB_H);
}

void main()
{
    int r = clamp(int(floor(tcoord.y * float(BOB_H))), 0, BOB_H - 1);
    if ((r & 1) == BOB_P)
    {
        hdr_output = textureLod(scanout_img, vec2(tcoord.x, row_v(r)), 0.0);
        return;
    }
    int r_up = (r > 0) ? (r - 1) : (r + 1);
    int r_dn = (r + 1 < BOB_H) ? (r + 1) : (r - 1);
    vec4 a = textureLod(scanout_img, vec2(tcoord.x, row_v(r_up)), 0.0);
    vec4 b = textureLod(scanout_img, vec2(tcoord.x, row_v(r_dn)), 0.0);
    hdr_output = 0.5 * (a + b);
}
