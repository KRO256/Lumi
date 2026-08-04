#include "Window.h"
#include "WaveView.h"
#include <iostream>

const int Window::kFontSizes[8] = { 10, 12, 14, 16, 18, 22, 28, 36 };

Window::Window(const char* title, int w, int h)
    : focusedWidget(nullptr), waveView(nullptr), running(true) {
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();
    win = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                           w, h, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
    for(int i = 0; i < 8; ++i) {
        fonts[i] = TTF_OpenFont("assets/font.ttf", kFontSizes[i]);
        if(!fonts[i]) {
            std::cerr << "Font load error: " << TTF_GetError() << std::endl;
            break;
        }
    }
    SDL_StartTextInput();
}

Window::~Window() {
    for(int i = 0; i < 8; ++i) TTF_CloseFont(fonts[i]);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(win);
    TTF_Quit();
    SDL_Quit();
}

TTF_Font* Window::fontAt(int px) {
    for(int i = 0; i < 8; ++i) {
        if(fonts[i] && kFontSizes[i] == px) return fonts[i];
    }
    return fonts[4];
}

void Window::addWidget(std::unique_ptr<Widget> w) {
    widgets.push_back(std::move(w));
}

void Window::setWaveView(WaveView* wv) {
    waveView = wv;
}

void Window::run() {
    SDL_Event e;
    while(running) {
        while(SDL_PollEvent(&e)) {
            if(e.type == SDL_QUIT) {
                running = false;
                continue;
            }
            if(e.type == SDL_DROPFILE) {
                if(onDropFile && e.drop.file) {
                    onDropFile(e.drop.file);
                    SDL_free(e.drop.file);
                }
                continue;
            }
            if(e.type == SDL_TEXTINPUT ||
               (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_BACKSPACE)) {
                if(focusedWidget) focusedWidget->handleEvent(e);
                continue;
            }
            if(e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_RETURN) {
                if(focusedWidget) {
                    focusedWidget->focused = false;
                    focusedWidget = nullptr;
                }
                continue;
            }
            if(e.type == SDL_KEYDOWN && e.key.keysym.sym != SDLK_ESCAPE) {
                if(onKey) onKey(e.key.keysym.sym);
                continue;
            }
            if(e.type == SDL_MOUSEBUTTONDOWN) {
                // 可視ウィジェットのみヒットテスト
                Widget* hit = nullptr;
                for(auto it = widgets.rbegin(); it != widgets.rend(); ++it) {
                    if(!(*it)->visible) continue;
                    if((*it)->contains(e.button.x, e.button.y)) {
                        hit = it->get();
                        break;
                    }
                }
                if(hit) {
                    if(focusedWidget && focusedWidget != hit) focusedWidget->focused = false;
                    focusedWidget = hit;
                    hit->focused = true;
                } else {
                    if(focusedWidget) focusedWidget->focused = false;
                    focusedWidget = nullptr;
                }
            }
            for(size_t i = 0; i < widgets.size(); ++i) {
                if(widgets[i]->visible) widgets[i]->handleEvent(e);
            }
            if(waveView) waveView->handleEvent(e);
        }
        SDL_SetRenderDrawColor(renderer, 30,30,30,255);
        SDL_RenderClear(renderer);
        for(size_t i = 0; i < widgets.size(); ++i) {
            if(widgets[i]->visible) widgets[i]->draw(renderer);
        }
        if(waveView) waveView->draw(renderer);
        if(onFrame) onFrame();
        SDL_RenderPresent(renderer);
        SDL_Delay(16); // 簡易的なフレームレート制限
    }
}
