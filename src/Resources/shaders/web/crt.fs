#version 100

// highp keeps the scanlines accurate on phones
#ifdef GL_FRAGMENT_PRECISION_HIGH
precision highp float;
#else
precision mediump float;
#endif

// Raylib default vertex shader outputs
varying vec2 fragTexCoord;
varying vec4 fragColor;

// Raylib default uniforms
uniform sampler2D texture0;
uniform vec4 colDiffuse;

// Custom uniform: set this to your low-res RenderTexture2D dimensions (e.g., 320x180)
uniform vec2 resolution;

// Tweakable CRT parameters
const float CURVATURE = 0.1;        // 0.0 = flat, 0.15 = curved tube
const float SCANLINE_WEIGHT = 0.20;  // 0.0 to 1.0 (scanline darkness)
const float BLEED_WEIGHT = 0.5;     // 0.0 to 1.0 (horizontal RGB softness)
const float VIGNETTE_STRENGTH = 0.15;

vec2 curveUV(vec2 uv) {
    uv = uv * 2.0 - 1.0;
    vec2 offset = abs(uv.yx) / vec2(6.0, 4.0);
    uv = uv + uv * offset * offset * (CURVATURE * 10.0);
    uv = uv * 0.5 + 0.5;
    return uv;
}

void main() {
    vec2 uv = curveUV(fragTexCoord);

    // Black border outside the curved tube
    if (uv.x < 0.0 || uv.x > 1.0 || uv.y < 0.0 || uv.y > 1.0) {
        gl_FragColor = vec4(0.0, 0.0, 0.0, 1.0);
        return;
    }

    // Horizontal color bleed
    vec2 texel = 1.0 / resolution;
    vec3 col = texture2D(texture0, uv).rgb;
    vec3 left = texture2D(texture0, uv - vec2(texel.x, 0.0)).rgb;
    vec3 right = texture2D(texture0, uv + vec2(texel.x, 0.0)).rgb;
    col = mix(col, (left + col + right) / 3.0, BLEED_WEIGHT);

    // Scanlines locked to native vertical pixel grid
    float scanline = sin(fragTexCoord.y * resolution.y * 3.14159265 * 2.0);
    scanline = (scanline * 0.5 + 0.5);
    col *= mix(1.0, scanline, SCANLINE_WEIGHT);

    // Subtle aperture grille (RGB subpixel tint)
    float grille = mod(gl_FragCoord.x, 3.0);
    vec3 mask = vec3(0.92);
    if (grille < 1.0) mask.r = 1.05;
    else if (grille < 2.0) mask.g = 1.05;
    else mask.b = 1.05;
    col *= mask;

    // Corner vignette
    vec2 vigUV = uv * (1.0 - uv.yx);
    float vig = vigUV.x * vigUV.y * 15.0;
    vig = pow(vig, VIGNETTE_STRENGTH);
    col *= clamp(vig, 0.0, 1.0);

    // Brightness compensation and raylib tint multiplication
    col *= 1.15;
    gl_FragColor = vec4(col, 1.0) * colDiffuse * fragColor;
}