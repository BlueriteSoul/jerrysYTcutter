# builds and works, but has buggy video seeking
g++ main.c -o webview_example -Ilibs/webview $(pkg-config --cflags --libs gtk4 webkitgtk-6.0) -ldl
# trying this, if it solves the buggy seeking -> as buggy as above
# g++ main.c -o webview_example -Ilibs/webview $(pkg-config --cflags --libs gtk+-3.0 webkit2gtk-4.0) -ldl
