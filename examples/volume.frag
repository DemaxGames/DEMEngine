#version 330 core

in vec3 fPos;
out vec4 FragColor;

// uniform float time;
uniform vec3 viewPos;
uniform mat4 uInvModel; // inverse(uModel) calculated on CPU


vec2 intersectBox(vec3 rayOrigin, vec3 rayDir) {
    vec3 boxMin = vec3(-1.5);
    vec3 boxMax = vec3(1.5);
    vec3 t0 = (boxMin - rayOrigin) / rayDir;
    vec3 t1 = (boxMax - rayOrigin) / rayDir;
    vec3 tMin = min(t0, t1);
    vec3 tMax = max(t0, t1);
    float tNear = max(max(tMin.x, tMin.y), tMin.z);
    float tFar = min(min(tMax.x, tMax.y), tMax.z);
    return vec2(max(tNear, 0.0), tFar); // max(tNear, 0.0) handles camera inside box
}

float sampleDensity(vec3 localPos) {
    float dist = length(localPos);
    return clamp(1.0 - smoothstep(0.1, 0.45, dist), 0.0, 1.0);
}

void main() {
    // Convert camera and fragment into cube's local space
    vec3 rayOrigin = (uInvModel * vec4(viewPos, 1.0)).xyz;
    vec3 rayTarget = (uInvModel * vec4(fPos, 1.0)).xyz;
    vec3 rayDir = normalize(rayTarget - rayOrigin);

    vec2 hit = intersectBox(rayOrigin, rayDir);
    if (hit.x >= hit.y) discard;

    const int STEPS = 32;
    float stepSize = (hit.y - hit.x) / float(STEPS);
    float t = hit.x;

    vec3 accumulatedColor = vec3(0.0);
    float transmittance = 1.0;

    for (int i = 0; i < STEPS; i++) {
        vec3 pos = rayOrigin + rayDir * (t + stepSize * 0.5);
        float density = sampleDensity(pos);

        if (density > 0.001) {
            // Beer-Lambert absorption
            float sigma = 5.0; // Absorption coefficient
            float stepTransmittance = exp(-density * sigma * stepSize);
            
            vec3 lightColor = vec3(1.0, 0.85, 0.7);
            accumulatedColor += transmittance * lightColor * (1.0 - stepTransmittance);
            transmittance *= stepTransmittance;

            // Early exit when opaque
            if (transmittance < 0.01) break;
        }
        t += stepSize;
    }

    FragColor = vec4(accumulatedColor, 1.0 - transmittance);
}