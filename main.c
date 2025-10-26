#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

/* Declaraciones externas de Flex */
int yylex();
extern FILE *yyin;
extern void setOutputHWND(HWND hwnd);

HWND hTextInput, hTextOutput;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch(uMsg) {
        case WM_CREATE: {
            CreateWindow("STATIC", "Entrada:", WS_VISIBLE | WS_CHILD, 10, 10, 60, 20, hwnd, NULL, NULL, NULL);
            hTextInput = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | WS_VSCROLL,
                                      10, 30, 410, 100, hwnd, NULL, NULL, NULL);

            CreateWindow("BUTTON", "Analizar", WS_VISIBLE | WS_CHILD, 10, 140, 100, 30, hwnd, (HMENU)1, NULL, NULL);
            CreateWindow("BUTTON", "Limpiar", WS_VISIBLE | WS_CHILD, 120, 140, 100, 30, hwnd, (HMENU)2, NULL, NULL);
            CreateWindow("BUTTON", "Guardar", WS_VISIBLE | WS_CHILD, 230, 140, 100, 30, hwnd, (HMENU)3, NULL, NULL);

            CreateWindow("STATIC", "Salida:", WS_VISIBLE | WS_CHILD, 10, 180, 60, 20, hwnd, NULL, NULL, NULL);
            hTextOutput = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_READONLY | WS_VSCROLL,
                                       10, 200, 410, 200, hwnd, NULL, NULL, NULL);
        } break;

        case WM_COMMAND: {
            if(LOWORD(wParam) == 1) { // Analizar
                int len = GetWindowTextLength(hTextInput) + 1;
                char *input = (char*)malloc(len);
                GetWindowText(hTextInput, input, len);

                FILE *tmp = fopen("tmp_input.txt", "w");
                fprintf(tmp, "%s", input);
                fclose(tmp);
                free(input);

                yyin = fopen("tmp_input.txt", "r");
                if(yyin) {
                    setOutputHWND(hTextOutput);
                    yylex();
                    fclose(yyin);
                }
            } 
            else if(LOWORD(wParam) == 2) { // Limpiar
                SetWindowText(hTextInput, "");
                SetWindowText(hTextOutput, "");
            } 
            else if(LOWORD(wParam) == 3) { // Guardar salida
                char buffer[10000];
                GetWindowText(hTextOutput, buffer, sizeof(buffer));
                FILE *out = fopen("salida.txt", "w");
                if(out) {
                    fprintf(out, "%s", buffer);
                    fclose(out);
                    MessageBox(hwnd, "Resultado guardado en salida.txt", "Guardado", MB_OK | MB_ICONINFORMATION);
                }
            }
        } break;

        case WM_DESTROY:
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "LexGUI";
    RegisterClass(&wc);

    HWND hwnd = CreateWindow("LexGUI", "Analizador Léxico GUI (FLEX + C)", WS_OVERLAPPEDWINDOW,
                             100, 100, 450, 480, NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while(GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
