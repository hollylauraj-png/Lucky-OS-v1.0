/* Lucky OS v1.0 - Official Lachie Open Source Edition */
void draw_desktop(unsigned short* vm, int selected, int brightness);
void draw_market(unsigned short* vm, int app_selected, int brightness);
void draw_settings(unsigned short* vm, int brightness);
void draw_start_menu(unsigned short* vm, int start_selected, int br);
void wait(int speed);

void k_main() {
    unsigned short* video_memory = (unsigned short*)0xB8000;
    int in_desktop = 0, menu_mode = 0; 
    int selected = 0, app_selected = 0, brightness = 15, start_selected = 0; 
    
    // THE NEW OFFICIAL BOOT MESSAGE!
    char* msg = "LUCKY OS: 'H' FOR DESKTOP | OPEN SOURCE/OPEN EDITING PROJECT BY LACHIE";
    
    for (int i = 0; i < 80 * 25; i++) video_memory[i] = (0x07 << 8) | ' ';
    for (int i = 0; msg[i] != '\0'; i++) video_memory[i] = (0x0F << 8) | msg[i];

    while(1) {
        unsigned char scan;
        __asm__ volatile ("inb %%dx, %%al" : "=a" (scan) : "d" (0x60));

        if (scan == 0x23 && !in_desktop) { in_desktop = 1; draw_desktop(video_memory, selected, brightness); wait(1); }

        if (in_desktop) {
            if (scan == 0x01) { menu_mode = 0; draw_desktop(video_memory, selected, brightness); wait(1); }

            if (menu_mode == 0) {
                if (scan == 0x4B) { selected = 0; draw_desktop(video_memory, selected, brightness); wait(1); } 
                if (scan == 0x4D) { selected = 1; draw_desktop(video_memory, selected, brightness); wait(1); } 
                if (scan == 0x50) { selected = 2; draw_desktop(video_memory, selected, brightness); wait(1); } 
                if (scan == 0x1C) { 
                    if (selected == 0) { menu_mode = 1; draw_market(video_memory, app_selected, brightness); }
                    if (selected == 1) { menu_mode = 3; draw_settings(video_memory, brightness); }
                    if (selected == 2) { menu_mode = 2; draw_start_menu(video_memory, start_selected, brightness); }
                    wait(1);
                }
            } 
            else if (menu_mode == 3) {
                if (scan == 0x4B && brightness > 7) { brightness--; draw_settings(video_memory, brightness); wait(1); } 
                if (scan == 0x4D && brightness < 15) { brightness++; draw_settings(video_memory, brightness); wait(1); } 
            }
            else if (menu_mode == 1) {
                if (scan == 0x48 && app_selected > 0) { app_selected--; draw_market(video_memory, app_selected, brightness); wait(1); } 
                if (scan == 0x50 && app_selected < 9) { app_selected++; draw_market(video_memory, app_selected, brightness); wait(1); } 
            }
        }
    }
}

void wait(int speed) { for (volatile int i = 0; i < 20000000 * speed; i++); }

void draw_desktop(unsigned short* vm, int sel, int br) {
    unsigned char bg_col = (br > 10) ? 0x22 : 0x20; 
    for (int i = 0; i < 80 * 24; i++) vm[i] = (bg_col << 8) | ' '; 
    for (int i = 80 * 24; i < 80 * 25; i++) vm[i] = (0x70 << 8) | ' '; 
    unsigned char m_col = (sel == 0) ? 0x4F : (0x20 | (br - 8)); 
    char* m_icon = "[MARKET]";
    for (int i = 0; m_icon[i] != '\0'; i++) vm[162 + i] = (m_col << 8) | m_icon[i];
    unsigned char s_col = (sel == 1) ? 0x4F : (0x20 | (br - 8));
    char* s_icon = "[SETTINGS]";
    for (int i = 0; s_icon[i] != '\0'; i++) vm[172 + i] = (s_col << 8) | s_icon[i];
    unsigned char st_col = (sel == 2) ? 0x4F : 0x1F;
    char* start_btn = " START ";
    for (int i = 0; start_btn[i] != '\0'; i++) vm[(80 * 24) + i] = (st_col << 8) | start_btn[i];
}

void draw_settings(unsigned short* vm, int br) {
    for (int row = 5; row < 20; row++) for (int col = 15; col < 65; col++) vm[row * 80 + col] = (0x70 << 8) | ' ';
    char* title = "LUCKY OS SETTINGS - BY LACHIE";
    for (int i = 0; title[i] != '\0'; i++) vm[6 * 80 + 17 + i] = (0x70 << 8) | title[i];
    char* label = "BRIGHTNESS: < ";
    for (int i = 0; label[i] != '\0'; i++) vm[10 * 80 + 17 + i] = (0x70 << 8) | label[i];
    for (int i = 0; i < 10; i++) {
        unsigned char bar = (i < (br - 5)) ? '=' : '-';
        vm[10 * 80 + 31 + i] = (0x7F << 8) | bar;
    }
    vm[10 * 80 + 42] = (0x70 << 8) | '>';
}

void draw_market(unsigned short* vm, int app_sel, int br) {
    for (int row = 5; row < 20; row++) for (int col = 20; col < 60; col++) vm[row * 80 + col] = (0x00 << 8) | ' ';
    char* apps[] = {"1. Flappy OS", "2. Chat Lite", "3. Block Build", "4. Jump Master", "5. Video Play", 
                    "6. Music Synth", "7. Clock", "8. Explorer", "9. Navigator", "10. OS Settings"};
    for (int i = 0; i < 10; i++) {
        unsigned char color = (i == app_sel) ? 0x4F : br; 
        for (int j = 0; apps[i][j] != '\0'; j++) vm[(6 + i) * 80 + 22 + j] = (color << 8) | apps[i][j]; 
    }
}

void draw_start_menu(unsigned short* vm, int start_sel, int br) {
    for (int i = 0; i < 80 * 1; i++) vm[1920 + i] = (0x70 << 8) | ' ';
    char* opt = "[TERMINAL] [RESTART] [POWER]";
    for (int i = 0; opt[i] != '\0'; i++) vm[1922 + i] = (0x70 << 8) | opt[i];
}
