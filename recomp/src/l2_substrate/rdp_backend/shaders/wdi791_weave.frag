// wdi791_weave.frag — Motion-adaptive WEAVE deinterlace blit fragment.
// Compiles with -DWEAVE_H={480,576} -DWEAVE_P={0,1}.
// Consumes tcoord from the upstream fullscreen-triangle vertex shader.
// binding 0 = THIS field's scanout image; binding 1 = PRIOR field's scanout image.
//
// Preserves full 480i/576i vertical detail on static regions and thin 1px
// horizontal text/UI lines via temporal weave, while smoothly falling back to
// spatial linear interpolation between bracketing fresh rows of THIS field
// wherever temporal combing + neighborhood motion is detected.
#version 450

layout(location = 0) in vec2 tcoord;
layout(set = 0, binding = 0) uniform sampler2D scanout_img;
layout(set = 0, binding = 1) uniform sampler2D prior_field_img;
layout(location = 0) out vec4 hdr_output;

float row_v(int row)
{
    return (float(row) + 0.5) / float(WEAVE_H);
}

void main()
{
    int r = clamp(int(floor(tcoord.y * float(WEAVE_H))), 0, WEAVE_H - 1);
    int rp = r ^ 1;
    if ((r & 1) != WEAVE_P)
    {
        // Fresh scanline from THIS field (phase-matched row rp = r ^ 1).
        hdr_output = textureLod(scanout_img, vec2(tcoord.x, row_v(rp)), 0.0);
        return;
    }

    // Missing scanline of THIS field: compare PRIOR field pixel c against the
    // two bracketing fresh rows (a, b) of THIS field and adjacent PRIOR rows
    // (p_up, p_dn) to detect inter-field combing without softening static 1px lines.
    int r_up  = (r > 0) ? (r - 1) : (r + 1);
    int r_dn  = (r + 1 < WEAVE_H) ? (r + 1) : (r - 1);
    int r_up2 = (r >= 2) ? (r - 2) : r;
    int r_dn2 = (r + 2 < WEAVE_H) ? (r + 2) : r;

    vec4 a    = textureLod(scanout_img,     vec2(tcoord.x, row_v(r_up  ^ 1)), 0.0);
    vec4 b    = textureLod(scanout_img,     vec2(tcoord.x, row_v(r_dn  ^ 1)), 0.0);
    vec4 c    = textureLod(prior_field_img, vec2(tcoord.x, row_v(rp)),        0.0);
    vec4 p_up = textureLod(prior_field_img, vec2(tcoord.x, row_v(r_up2 ^ 1)), 0.0);
    vec4 p_dn = textureLod(prior_field_img, vec2(tcoord.x, row_v(r_dn2 ^ 1)), 0.0);

    vec3 lo = min(a.rgb, b.rgb);
    vec3 hi = max(a.rgb, b.rgb);
    vec3 over = max(vec3(0.0), max(lo - c.rgb, c.rgb - hi));
    float comb = max(over.r, max(over.g, over.b));

    vec3 d_up = abs(a.rgb - p_up.rgb);
    vec3 d_dn = abs(b.rgb - p_dn.rgb);
    float adj_diff = max(max(d_up.r, max(d_up.g, d_up.b)),
                         max(d_dn.r, max(d_dn.g, d_dn.b)));

    float motion = smoothstep(0.025, 0.085, min(comb, adj_diff));
    vec4 spatial = 0.5 * (a + b);
    hdr_output = mix(c, spatial, motion);
}
