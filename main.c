#include "raylib.h"
#include "raymath.h"
#include <math.h>

#define R 2.0f
#define PI 3.14159265358979323846f


/**
 * @brief Draws a grid on the XY plane.
 *
 * This function creates a square grid centered at the origin (0, 0, 0).
 * The grid is useful for visualizing positions and orientations in 3D space.
 * The X-axis and Y-axis are highlighted in a different color to make them
 * easier to identify.
 *
 * @param slices Number of grid divisions along each axis.
 * @param spacing Distance between two adjacent grid lines.
 */
void DrawGridXY(int slices, float spacing)
{
    int half = slices / 2;

    for (int i = -half; i <= half; i++)
    {
        Color c = (i == 0) ? GRAY : LIGHTGRAY;

        // Vertical lines
        DrawLine3D(
            (Vector3){i * spacing, -half * spacing, 0},
            (Vector3){i * spacing, half * spacing, 0},
            c);

        // Horizontal lines
        DrawLine3D(
            (Vector3){-half * spacing, i * spacing, 0},
            (Vector3){half * spacing, i * spacing, 0},
            c);
    }
}

/**
 * @brief These functions implement the quantum gates that can be applied to the qubit.
 * 
 * @param state Pointer to the current state of the qubit represented as a Vector3.
 * @param theta Pointer to the polar angle of the qubit state on the Bloch sphere
 * @param phi Pointer to the azimuthal angle of the qubit state on the Bloch sphere
 * 
 * @return The updated state of the qubit after applying the gate.
 * 
 * @note For understanding the mathematical representation of these gates, 
 *       and the princple supporting these functions, please refer to quantum_gates.html
 *       in the project directory. 
 */
Vector3 initialGate(Vector3 *state, float *theta, float *phi);
Vector3 pauliXGate(Vector3 *state, float *theta, float *phi);
Vector3 pauliYGate(Vector3 *state, float *theta, float *phi);
Vector3 pauliZGate(Vector3 *state, float *theta, float *phi);
Vector3 pauliSPhaseGate(Vector3 *state, float *theta, float *phi);
Vector3 pauliTPhaseGate(Vector3 *state, float *theta, float *phi);

int main(void)
{

    const int screenWidth = 1200;
    const int screenHeight = 700;

    InitWindow(screenWidth, screenHeight, "Bloch Sphere Simulation");

    // Default camera setup.
    // The camera is positioned so it looks toward the origin (0, 0, 0).
    // In this view, the Z-axis points upward, the X-axis points to the right,
    // and the Y-axis points to the left.
    // Keep this camera configuration unchanged to maintain a consistent view.
    Camera3D camera = {0};
    camera.position = (Vector3){4.0f, -4.0f, 4.0f};
    camera.target = (Vector3){0.0f, 0.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.up = (Vector3){0.0f, 0.0f, 1.0f};   
    camera.projection = CAMERA_PERSPECTIVE;

    const Vector3 zstart = {0, 0, -3.0f};
    const Vector3 zend = {0, 0, 3.0f};

    const Vector3 xstart = {-3.0f, 0, 0};
    const Vector3 xend = {3.0f, 0, 0};

    const Vector3 ystart = {0, -3.0f, 0};
    const Vector3 yend = {0, 3.0f, 0};

    float theta = 0.0f;
    float phi = PI / 2.0f;
    Vector3 state = {
        R * sinf(theta) * cosf(phi),
        R * sinf(theta) * sinf(phi),
        R * cosf(theta)};

    int currentGate = 0;
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {

        // Keyboard controls for applying quantum gates.
        //
        // Pressing a key applies the corresponding quantum gate to the qubit,
        // updates its position on the Bloch sphere, and stores the selected
        // gate in 'currentGate'. The currentGate value is later used to display
        // the name of the active gate on the screen.
        if (IsKeyPressed(KEY_X)) {
            pauliXGate(&state, &theta, &phi);
            currentGate = 1;
        }
        else if (IsKeyPressed(KEY_Y)) {
            pauliYGate(&state, &theta, &phi);
            currentGate = 2;
        }

        else if (IsKeyPressed(KEY_Z)) {
            pauliZGate(&state, &theta, &phi);
            currentGate = 3;
        }
        else if (IsKeyPressed(KEY_S)) {
            pauliSPhaseGate(&state, &theta, &phi);
            currentGate = 4;
        }
        else if (IsKeyPressed(KEY_T)) {
            pauliTPhaseGate(&state, &theta, &phi);
            currentGate = 5;
        }
        else if (IsKeyPressed(KEY_I)) {
            initialGate(&state, &theta, &phi);
            currentGate = 0;
        }

        BeginDrawing();

        ClearBackground(RAYWHITE);

        BeginMode3D(camera);

        // Draw a wireframe sphere to represent the Bloch sphere.
        //
        // Using DrawSphereWires with a faded color gives the sphere a transparent
        // appearance, making it easier to see the qubit state and coordinate axes
        // inside the sphere.
        //
        // In the future, this can be replaced with a textured or custom-rendered
        // sphere for a smoother and more realistic transparent effect.
        DrawSphereWires((Vector3){0, 0, 0}, R, 32, 32, Fade(LIGHTGRAY, 0.3f));

        // Draw the X, Y, and Z axes using cylinders.
        //
        // DrawCylinderEx is used instead of DrawLine3D because it allows the
        // thickness of each axis to be adjusted, making the axes easier to see
        // in the 3D scene.
        //
        // The current thickness provides good visibility. It is recommended to
        // keep these values unchanged unless a different visual style is needed.
        DrawCylinderEx(zstart, zend, 0.02f, 0.02f, 16, RED);
        DrawCylinderEx(xstart, xend, 0.02f, 0.02f, 16, GREEN);
        DrawCylinderEx(ystart, yend, 0.02f, 0.02f, 16, BLUE);

        // Draw the qubit state
        DrawCylinderEx((Vector3){0, 0, 0}, state, 0.05f, 0.05f, 16, PURPLE);

        DrawGridXY(20, 1.0f);

        EndMode3D();

        switch (currentGate)
        {
        case 0:
            DrawText("Initial", 980, 50, 20, DARKBLUE);
            break;
        case 1:
            DrawText("Pauli-X", 980, 50, 20, DARKBLUE);
            break;
        case 2:
            DrawText("Pauli-Y", 980, 50, 20, DARKBLUE);
            break;
        case 3:
            DrawText("Pauli-Z", 980, 50, 20, DARKBLUE);
            break;
        case 4:
            DrawText("Phase-S", 980, 50, 20, DARKBLUE);
            break;  
        case 5:
            DrawText("Phase-T", 980, 50, 20, DARKBLUE);
            break;
        default:
            break;
        }

        DrawText("Press X, Y, Z, S, T, or I to apply a quantum gate", 20, 20, 20, DARKBLUE);

        // Draw labels for the six basis states on the Bloch sphere.
        //
        // The 3D positions of the basis states are first converted to 2D screen
        // coordinates using GetWorldToScreen(). The labels are then drawn at the
        // corresponding screen positions.
        //
        // The 'offset' value places each label slightly outside the Bloch sphere
        // so that the text does not overlap with the sphere.
        float offset = 0.5f;

        Vector2 sx = GetWorldToScreen((Vector3){R + offset, 0, 0}, camera);
        DrawText("|+>", sx.x, sx.y, 20, BLACK);
        sx = GetWorldToScreen((Vector3){-R - offset, 0, 0}, camera);
        DrawText("|->", sx.x, sx.y, 20, BLACK);

        Vector2 sy = GetWorldToScreen((Vector3){0, R + offset, 0}, camera);
        DrawText("|+i>", sy.x, sy.y, 20, BLACK);
        sy = GetWorldToScreen((Vector3){0, -R - offset, 0}, camera);
        DrawText("|-i>", sy.x, sy.y, 20, BLACK);

        Vector2 sz = GetWorldToScreen((Vector3){0, 0, R + offset}, camera);
        DrawText("|0>", sz.x, sz.y, 20, BLACK);
        sz = GetWorldToScreen((Vector3){0, 0, -R - offset}, camera);
        DrawText("|1>", sz.x, sz.y, 20, BLACK);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}

Vector3 initialGate(Vector3 *state, float *theta, float *phi)
{
    *theta = 0.0f;
    *phi = 0.0f;

    state->x = R * sinf(*theta) * cosf(*phi);
    state->y = R * sinf(*theta) * sinf(*phi);
    state->z = R * cosf(*theta);
    return *state;
}


Vector3 pauliXGate(Vector3 *state, float *theta, float *phi)
{
    *theta = PI - *theta;
    *phi = -*phi;

    state->x = R * sinf(*theta) * cosf(*phi);
    state->y = R * sinf(*theta) * sinf(*phi);
    state->z = R * cosf(*theta);
    return *state;
}

Vector3 pauliYGate(Vector3 *state, float *theta, float *phi)
{
    *theta = PI - *theta;
    *phi = PI - *phi;

    state->x = R * sinf(*theta) * cosf(*phi);
    state->y = R * sinf(*theta) * sinf(*phi);
    state->z = R * cosf(*theta);
    return *state;
}

Vector3 pauliZGate(Vector3 *state, float *theta, float *phi)
{
    *theta = *theta;
    *phi = *phi + PI;

    state->x = R * sinf(*theta) * cosf(*phi);
    state->y = R * sinf(*theta) * sinf(*phi);
    state->z = R * cosf(*theta);
    return *state;
}

Vector3 pauliSPhaseGate(Vector3 *state, float *theta, float *phi)
{
    *theta = *theta;
    *phi = *phi + PI / 2;

    state->x = R * sinf(*theta) * cosf(*phi);
    state->y = R * sinf(*theta) * sinf(*phi);
    state->z = R * cosf(*theta);
    return *state;
}


Vector3 pauliTPhaseGate(Vector3 *state, float *theta, float *phi)
{
    *theta = *theta;
    *phi = *phi + PI / 4;

    state->x = R * sinf(*theta) * cosf(*phi);
    state->y = R * sinf(*theta) * sinf(*phi);
    state->z = R * cosf(*theta);
    return *state;
}