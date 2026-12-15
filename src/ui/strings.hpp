#pragma once
#include <windows.h>

namespace ni::strings {
inline bool english(){
  static const bool use_english=PRIMARYLANGID(GetUserDefaultUILanguage())!=LANG_TURKISH;
  return use_english;
}
inline const wchar_t* msg_nativeisland_quick_tools(){return english()?L"NativeIsland · Quick tools":L"NativeIsland · Hızlı Araçlar";}
inline const wchar_t* msg_apps_ctrl_d_to_favorite_start_with_to_find_files(){return english()?L"Apps · Ctrl+D to favorite · Start with / to find files":L"Uygulamalar · Ctrl+D favori · Dosya aramak için / ile başlayın";}
inline const wchar_t* msg_favorite_ctrl_d(){return english()?L"★ Favorite (Ctrl+D)":L"★ Favori (Ctrl+D)";}
inline const wchar_t* msg_open(){return english()?L"Open":L"Aç";}
inline const wchar_t* msg_refresh(){return english()?L"Refresh":L"Yenile";}
inline const wchar_t* msg_local_note_autosave_ctrl_s(){return english()?L"Local note · Autosave · Ctrl+S":L"Yerel not · Otomatik kayıt · Ctrl+S";}
inline const wchar_t* msg_note_1(){return english()?L"Note 1":L"Not 1";}
inline const wchar_t* msg_note_2(){return english()?L"Note 2":L"Not 2";}
inline const wchar_t* msg_note_3(){return english()?L"Note 3":L"Not 3";}
inline const wchar_t* msg_note_4(){return english()?L"Note 4":L"Not 4";}
inline const wchar_t* msg_save_note(){return english()?L"Save note":L"Notu kaydet";}
inline const wchar_t* msg_calculator_and_parentheses(){return english()?L"Calculator (+ - * / and parentheses)":L"Hesap makinesi (+ - * / ve parantez)";}
inline const wchar_t* msg_calculate(){return english()?L"Calculate":L"Hesapla";}
inline const wchar_t* msg_timer_minutes(){return english()?L"Timer (minutes)":L"Zamanlayıcı (dakika)";}
inline const wchar_t* msg_start(){return english()?L"Start":L"Başlat";}
inline const wchar_t* msg_stop(){return english()?L"Stop":L"Durdur";}
inline const wchar_t* msg_wi_fi_setup(){return english()?L"Wi-Fi setup":L"Wi-Fi ayarı";}
inline const wchar_t* msg_bt_setup(){return english()?L"BT setup":L"BT ayarı";}
inline const wchar_t* msg_display(){return english()?L"Display":L"Ekran";}
inline const wchar_t* msg_sound(){return english()?L"Sound":L"Ses";}
inline const wchar_t* msg_windows_calculator(){return english()?L"Windows Calculator":L"Windows Hesap Makinesi";}
inline const wchar_t* msg_stopwatch(){return english()?L"Stopwatch":L"Kronometre";}
inline const wchar_t* msg_reset(){return english()?L"Reset":L"Sıfırla";}
inline const wchar_t* msg_scanning_start_menu(){return english()?L"Scanning Start menu…":L"Başlat menüsü taranıyor…";}
inline const wchar_t* msg_search_could_not_start(){return english()?L"Search could not start.":L"Arama başlatılamadı.";}
inline const wchar_t* msg_windows_search_unavailable(){return english()?L"Windows Search unavailable.":L"Windows Search kullanılamıyor.";}
inline const wchar_t* msg_no_matches_in_the_index(){return english()?L"No matches in the index.":L"İndekste eşleşme yok.";}
inline const wchar_t* msg_space_to_preview_enter_to_reveal_in_folder(){return english()?L"Space to preview · Enter to reveal in folder.":L"Space ile önizle · Enter ile konumu göster.";}
inline const wchar_t* msg_could_not_open_file_location(){return english()?L"Could not open file location.":L"Konum açılamadı.";}
inline const wchar_t* msg_show_in_folder(){return english()?L"Show in folder":L"Konumu aç";}
inline const wchar_t* msg_type_at_least_two_characters(){return english()?L"Type at least two characters.":L"En az iki karakter girin.";}
inline const wchar_t* msg_could_not_launch_the_application(){return english()?L"Could not launch the application.":L"Uygulama açılamadı.";}
inline const wchar_t* msg_could_not_read_this_note_editing_disabled(){return english()?L"Could not read this note. Editing disabled.":L"Not okunamadı. Yazma kapatıldı.";}
inline const wchar_t* msg_pause(){return english()?L"Pause":L"Duraklat";}
inline const wchar_t* msg_could_not_encode_note(){return english()?L"Could not encode note.":L"Not kodlanamadı.";}
inline const wchar_t* msg_could_not_create_notes_folder(){return english()?L"Could not create notes folder.":L"Not klasörü oluşturulamadı.";}
inline const wchar_t* msg_could_not_save_note(){return english()?L"Could not save note.":L"Not kaydedilemedi.";}
inline const wchar_t* msg_note_saved_locally(){return english()?L"Note saved locally.":L"Not yerel olarak kaydedildi.";}
inline const wchar_t* msg_invalid_calculation_or_division_by_zero(){return english()?L"Invalid calculation or division by zero.":L"Geçersiz işlem veya sıfıra bölme.";}
inline const wchar_t* msg_result(){return english()?L"Result — ":L"Sonuç: ";}
inline const wchar_t* msg_enter_1_180_minutes(){return english()?L"Enter 1–180 minutes.":L"1–180 dakika girin.";}
inline const wchar_t* msg_timer_could_not_start(){return english()?L"Timer could not start.":L"Zamanlayıcı başlatılamadı.";}
inline const wchar_t* msg_time_is_up(){return english()?L"Time is up.":L"Süre tamamlandı.";}
inline const wchar_t* msg_remaining(){return english()?L"Remaining — ":L"Kalan süre: ";}
inline const wchar_t* msg_min(){return english()?L" min ":L" dk ";}
inline const wchar_t* msg_sec(){return english()?L" sec":L" sn";}
inline const wchar_t* msg_could_not_open_windows_settings(){return english()?L"Could not open Windows settings.":L"Windows ayarı açılamadı.";}
inline const wchar_t* msg_shortcuts_found(){return english()?L" shortcuts found.":L" kısayol bulundu.";}
inline const wchar_t* msg_timer_stopped(){return english()?L"Timer stopped.":L"Zamanlayıcı durduruldu.";}
inline const wchar_t* msg_nativeisland_settings(){return english()?L"NativeIsland · Settings":L"NativeIsland · Ayarlar";}
inline const wchar_t* msg_appearance(){return english()?L"Appearance":L"Görünüm";}
inline const wchar_t* msg_behavior(){return english()?L"Behavior":L"Davranış";}
inline const wchar_t* msg_clipboard(){return english()?L"Clipboard":L"Pano";}
inline const wchar_t* msg_google_calendar(){return english()?L"Google Calendar":L"Google Takvim";}
inline const wchar_t* msg_notifications(){return english()?L"Notifications":L"Bildirimler";}
inline const wchar_t* msg_widgets(){return english()?L"Widgets":L"Widget’lar";}
inline const wchar_t* msg_changes_apply_immediately(){return english()?L"Changes apply immediately.":L"Değişiklikler anında uygulanır.";}
inline const wchar_t* msg_ok(){return english()?L"OK":L"Tamam";}
inline const wchar_t* msg_custom_accent(){return english()?L"Custom accent":L"Özel vurgu rengi";}
inline const wchar_t* msg_follow_windows_theme(){return english()?L"Follow Windows theme":L"Windows temasını takip et";}
inline const wchar_t* msg_island_shape(){return english()?L"Island shape":L"Ada biçimi";}
inline const wchar_t* msg_capsule(){return english()?L"Capsule":L"Kapsül";}
inline const wchar_t* msg_drop_attached_to_top(){return english()?L"Drop · attached to top":L"Damla · ekranın üstüne bağlı";}
inline const wchar_t* msg_top_gap(){return english()?L"Top gap":L"Üst boşluk";}
inline const wchar_t* msg_opacity(){return english()?L"Opacity":L"Opaklık";}
inline const wchar_t* msg_animation_duration(){return english()?L"Animation duration":L"Animasyon süresi";}
inline const wchar_t* msg_panel_width(){return english()?L"Panel width":L"Panel genişliği";}
inline const wchar_t* msg_shadow(){return english()?L"Shadow":L"Gölge";}
inline const wchar_t* msg_expand_on_hover(){return english()?L"Expand on hover":L"Fare üzerine gelince aç";}
inline const wchar_t* msg_collapse_on_leave(){return english()?L"Collapse on leave":L"Fare ayrılınca küçült";}
inline const wchar_t* msg_remember_last_tab(){return english()?L"Remember last tab":L"Son sekmeyi hatırla";}
inline const wchar_t* msg_keep_open_on_click(){return english()?L"Keep open on click":L"Tıklayınca açık tut";}
inline const wchar_t* msg_run_at_sign_in(){return english()?L"Run at sign-in":L"Windows başladığında aç";}
inline const wchar_t* msg_reduce_motion(){return english()?L"Reduce motion":L"Hareketi azalt";}
inline const wchar_t* msg_opening_animation(){return english()?L"Opening animation":L"Açılış animasyonu";}
inline const wchar_t* msg_smooth(){return english()?L"Smooth":L"Yumuşak";}
inline const wchar_t* msg_spring(){return english()?L"Spring":L"Yaylı";}
inline const wchar_t* msg_fast(){return english()?L"Fast":L"Hızlı";}
inline const wchar_t* msg_none(){return english()?L"None":L"Animasyonsuz";}
inline const wchar_t* msg_monitor(){return english()?L"Monitor":L"Monitör";}
inline const wchar_t* msg_monitor_alt(){return english()?L"Monitor ":L"Ek monitör ";}
inline const wchar_t* msg_primary_monitor(){return english()?L"Primary monitor":L"Ana monitör";}
inline const wchar_t* msg_horizontal_position(){return english()?L"Horizontal position":L"Yatay konum";}
inline const wchar_t* msg_left(){return english()?L"Left":L"Sol";}
inline const wchar_t* msg_center(){return english()?L"Center":L"Ortala";}
inline const wchar_t* msg_right(){return english()?L"Right":L"Sağ";}
inline const wchar_t* msg_toggle_visibility(){return english()?L"Toggle visibility":L"Gizle / göster kısayolu";}
inline const wchar_t* msg_win_key(){return english()?L"Win key":L"Win tuşu";}
inline const wchar_t* msg_smart_notifications(){return english()?L"Smart notifications":L"Akıllı bildirimler";}
inline const wchar_t* msg_show_bell_on_island(){return english()?L"Show bell on island":L"Ada içinde çan bildirimi";}
inline const wchar_t* msg_start_of_day(){return english()?L"Start of day":L"Gün başlangıcı";}
inline const wchar_t* msg_auto_clear(){return english()?L"Auto-clear":L"Otomatik temizleme";}
inline const wchar_t* msg_off(){return english()?L"Off":L"Kapalı";}
inline const wchar_t* msg_5_minutes(){return english()?L"5 minutes":L"5 dakika";}
inline const wchar_t* msg_15_minutes(){return english()?L"15 minutes":L"15 dakika";}
inline const wchar_t* msg_30_minutes(){return english()?L"30 minutes":L"30 dakika";}
inline const wchar_t* msg_1_hour(){return english()?L"1 hour":L"1 saat";}
inline const wchar_t* msg_2_hours(){return english()?L"2 hours":L"2 saat";}
inline const wchar_t* msg_24_hours(){return english()?L"24 hours":L"24 saat";}
inline const wchar_t* msg_also_expire_pinned_items(){return english()?L"Also expire pinned items":L"Sabit kayıtları da süre sonunda temizle";}
inline const wchar_t* msg_retention_for_copied_text_and_images(){return english()?L"Retention for copied text and images.":L"Kopyalanan metin ve görseller için saklama süresi.";}
inline const wchar_t* msg_save_pinned_text_with_windows_dpapi_64k_characters(){return english()?L"Save pinned text with Windows DPAPI (64K characters)":L"Sabit metinleri Windows DPAPI ile sakla (64K karakter)";}
inline const wchar_t* msg_to_save_pins_enable_clipboard_monitoring_and_turn_off_pin_expiry_images_stay_in_memory_disabling_monitoring_clears_saved_pins(){return english()?L"To save pins, enable clipboard monitoring and turn off pin expiry. Images stay in memory. Disabling monitoring clears saved pins.":L"Kalıcı kayıt için pano izlemeyi açın ve sabit kayıtların süre sınırını kapatın. Görseller yalnızca bellekte tutulur. İzlemeyi kapatınca kayıtlar silinir.";}
inline const wchar_t* msg_quick_tools_shortcut(){return english()?L"Quick tools shortcut":L"Hızlı araçlar kısayolu";}
inline const wchar_t* msg_connect_google_json(){return english()?L"Connect Google (JSON)":L"Google bağla (JSON)";}
inline const wchar_t* msg_sync(){return english()?L"Sync":L"Eşitle";}
inline const wchar_t* msg_disconnect(){return english()?L"Disconnect":L"Bağlantıyı kaldır";}
inline const wchar_t* msg_visible_calendars(){return english()?L"Visible calendars":L"Gösterilecek takvimler";}
inline const wchar_t* msg_apply_selection(){return english()?L"Apply selection":L"Seçimi uygula";}
inline const wchar_t* msg_show_windows_notifications_on_island(){return english()?L"Show Windows notifications on island":L"Windows bildirimlerini adada göster";}
inline const wchar_t* msg_show_message_titles_and_content(){return english()?L"Show message titles and content":L"Mesaj başlığını ve içeriğini göster";}
inline const wchar_t* msg_grant_access(){return english()?L"Grant access":L"Erişim izni ver";}
inline const wchar_t* msg_windows_notification_settings(){return english()?L"Windows notification settings":L"Windows bildirim ayarları";}
inline const wchar_t* msg_allow_tasks(){return english()?L"Allow Tasks":L"Tasks izni ver";}
inline const wchar_t* msg_connect_via_json(){return english()?L"Connect via JSON":L"JSON ile bağla";}
inline const wchar_t* msg_task_list(){return english()?L"Task list":L"Görev listesi";}
inline const wchar_t* msg_sync_now(){return english()?L"Sync now":L"Şimdi eşitle";}
inline const wchar_t* msg_top_left(){return english()?L"Top left":L"Sol üst";}
inline const wchar_t* msg_top_right(){return english()?L"Top right":L"Sağ üst";}
inline const wchar_t* msg_bottom_left(){return english()?L"Bottom left":L"Sol alt";}
inline const wchar_t* msg_bottom_right(){return english()?L"Bottom right":L"Sağ alt";}
inline const wchar_t* msg_empty(){return english()?L"Empty":L"Boş";}
inline const wchar_t* msg_selecting_a_card_from_another_position_swaps_the_two_cards(){return english()?L"Selecting a card from another position swaps the two cards.":L"Bir kartı başka konuma taşırsanız iki kart yer değiştirir.";}
inline const wchar_t* msg_glass_highlight_and_translucent_background(){return english()?L"Glass highlight and translucent background":L"Cam yansıması ve saydam zemin";}
inline const wchar_t* msg_customize_your_island(){return english()?L"Customize your island.":L"Adanı kendine göre düzenle.";}
inline const wchar_t* msg_theme_and_appearance(){return english()?L"Theme and appearance":L"Tema ve görünüm";}
inline const wchar_t* msg_behavior_and_position(){return english()?L"Behavior and position":L"Davranış ve konum";}
inline const wchar_t* msg_clipboard_and_privacy(){return english()?L"Clipboard and privacy":L"Pano ve gizlilik";}
inline const wchar_t* msg_windows_notifications(){return english()?L"Windows notifications":L"Windows bildirimleri";}
inline const wchar_t* msg_google_tasks_to_do(){return english()?L"Google Tasks · To-do":L"Google Tasks · Yapılacaklar";}
inline const wchar_t* msg_system_widgets(){return english()?L"System widgets":L"Sistem widget’ları";}
inline const wchar_t* msg_files(){return english()?L"Files":L"Dosya";}
inline const wchar_t* msg_media(){return english()?L"Media":L"Medya";}
inline const wchar_t* msg_apps(){return english()?L"Apps":L"Uygulamalar";}
inline const wchar_t* msg_reminders(){return english()?L"Reminders":L"Hatırlatıcılar";}
inline const wchar_t* msg_yesterday(){return english()?L"Yesterday":L"Dün";}
inline const wchar_t* msg_today(){return english()?L"Today":L"Bugün";}
inline const wchar_t* msg_tomorrow(){return english()?L"Tomorrow":L"Yarın";}
inline const wchar_t* msg_entries(){return english()?L" entries":L" kayıt";}
inline const wchar_t* msg_no_reminders_yesterday(){return english()?L"No reminders yesterday":L"Dün için hatırlatıcı yok";}
inline const wchar_t* msg_no_reminders_tomorrow(){return english()?L"No reminders tomorrow":L"Yarın için hatırlatıcı yok";}
inline const wchar_t* msg_no_reminders_today(){return english()?L"No reminders today":L"Bugün için hatırlatıcı yok";}
inline const wchar_t* msg_google_calendar_alt(){return english()?L" · Google Calendar":L" · Google Takvim";}
inline const wchar_t* msg_local(){return english()?L" · Local":L" · Yerel";}
inline const wchar_t* msg_done(){return english()?L" · Done":L" · Tamamlandı";}
inline const wchar_t* msg_add_reminder(){return english()?L"Add reminder":L"Hatırlatıcı ekle";}
inline const wchar_t* msg_system_monitor(){return english()?L"System monitor":L"Sistem izleme";}
inline const wchar_t* msg_measuring(){return english()?L"Measuring":L"Ölçülüyor";}
inline const wchar_t* msg_processor_usage(){return english()?L"Processor usage":L"İşlemci kullanımı";}
inline const wchar_t* msg_unavailable(){return english()?L"Unavailable":L"Veri yok";}
inline const wchar_t* msg_busiest_gpu_engine(){return english()?L"Busiest GPU engine":L"En yoğun GPU motoru";}
inline const wchar_t* msg_waiting_for_memory_sample(){return english()?L"Waiting for memory sample":L"Bellek ölçümü bekleniyor";}
inline const wchar_t* msg_system_drive(){return english()?L"System drive":L"Sistem diski";}
inline const wchar_t* msg_down(){return english()?L"Down ":L"İndir ";}
inline const wchar_t* msg_up(){return english()?L"   Up ":L"   Yükle ";}
inline const wchar_t* msg_adapter_traffic(){return english()?L"Adapter traffic · ":L"Toplam adaptör trafiği · ";}
inline const wchar_t* msg_no_active_media_session(){return english()?L"No active media session":L"Aktif medya oturumu yok";}
inline const wchar_t* msg_play_music_in_spotify_or_your_browser(){return english()?L"Play music in Spotify or your browser":L"Spotify veya tarayıcınızda medya oynatın";}
inline const wchar_t* msg_playing(){return english()?L" · Playing":L" · Oynatılıyor";}
inline const wchar_t* msg_paused(){return english()?L" · Paused":L" · Duraklatıldı";}
inline const wchar_t* msg_file_shelf(){return english()?L"File shelf":L"Dosya rafı";}
inline const wchar_t* msg_drop_files_here(){return english()?L"Drop files here":L"Dosyaları buraya sürükle";}
inline const wchar_t* msg_original_files_stay_in_place(){return english()?L"Original files stay in place":L"Kaynak dosyalar yerlerinde kalır";}
inline const wchar_t* msg_clipboard_history(){return english()?L"Clipboard history":L"Pano geçmişi";}
inline const wchar_t* msg_stop_monitoring(){return english()?L"Stop monitoring":L"İzlemeyi durdur";}
inline const wchar_t* msg_enable_monitoring(){return english()?L"Enable monitoring":L"İzlemeyi etkinleştir";}
inline const wchar_t* msg_search_clipboard(){return english()?L"Search clipboard…":L"Pano içinde ara…";}
inline const wchar_t* msg_find(){return english()?L"Find — ":L"Ara: ";}
inline const wchar_t* msg_no_text_or_images_copied_yet(){return english()?L"No text or images copied yet":L"Henüz kopyalanan metin veya görsel yok";}
inline const wchar_t* msg_clipboard_monitoring_off(){return english()?L"Clipboard monitoring off":L"Pano izleme kapalı";}
inline const wchar_t* msg_no_matches(){return english()?L"No matches":L"Arama sonucu yok";}
inline const wchar_t* msg_clear_unpinned(){return english()?L"Clear unpinned":L"Sabit olmayanı sil";}
inline const wchar_t* msg_volume_mixer(){return english()?L"Volume mixer":L"Ses mikseri";}
inline const wchar_t* msg_select_output(){return english()?L"Select output":L"Çıkış seç";}
inline const wchar_t* msg_microphone_muted(){return english()?L"Microphone muted":L"Mikrofon kapalı";}
inline const wchar_t* msg_microphone_on(){return english()?L"Microphone on":L"Mikrofon açık";}
inline const wchar_t* msg_tasks(){return english()?L"Tasks":L"Yapılacaklar";}
inline const wchar_t* msg_choose_list(){return english()?L"Choose list":L"Liste seç";}
inline const wchar_t* msg_no_pending_tasks(){return english()?L"No pending tasks":L"Bekleyen görev yok";}
inline const wchar_t* msg_connect_google_tasks_in_settings(){return english()?L"Connect Google Tasks in Settings":L"Google Tasks bağlantısını ayarlardan aç";}
inline const wchar_t* msg_date(){return english()?L"Date · ":L"Tarih · ";}
inline const wchar_t* msg_syncing_with_google(){return english()?L"Syncing with Google…":L"Google ile eşitleniyor…";}
inline const wchar_t* msg_use_to_add_an_app_or_shortcut(){return english()?L"Use + to add an app or shortcut":L"+ ile uygulama veya kısayol ekle";}
inline const wchar_t* msg_collapse(){return english()?L"Collapse":L"Küçült";}
inline const wchar_t* msg_expand(){return english()?L"Expand":L"Genişlet";}
inline const wchar_t* msg_show_island(){return english()?L"Show island":L"Adayı göster";}
inline const wchar_t* msg_hide_island(){return english()?L"Hide island":L"Adayı tamamen gizle";}
inline const wchar_t* msg_settings_position_shortcut(){return english()?L"Settings / Position / Shortcut":L"Ayarlar / Konum / Kısayol";}
inline const wchar_t* msg_add_reminder_alt(){return english()?L"Add reminder…":L"Hatırlatıcı ekle…";}
inline const wchar_t* msg_quick_tools(){return english()?L"Quick tools":L"Hızlı araçlar";}
inline const wchar_t* msg_quick_tools_ctrl_alt_space(){return english()?L"Quick tools (Ctrl+Alt+Space)":L"Hızlı araçlar (Ctrl+Alt+Space)";}
inline const wchar_t* msg_quick_tools_alt_space(){return english()?L"Quick tools (Alt+Space)":L"Hızlı araçlar (Alt+Space)";}
inline const wchar_t* msg_quick_tools_ctrl_shift_space(){return english()?L"Quick tools (Ctrl+Shift+Space)":L"Hızlı araçlar (Ctrl+Shift+Space)";}
inline const wchar_t* msg_quick_tools_shortcut_unavailable(){return english()?L"Quick tools (shortcut unavailable)":L"Hızlı araçlar (kısayol kullanılamıyor)";}
inline const wchar_t* msg_stop_tracking_and_clear_totals(){return english()?L"Stop tracking and clear totals":L"Süre takibini kapat ve sil";}
inline const wchar_t* msg_track_time_for_this_session(){return english()?L"Track time for this session…":L"Oturum için süre takibini aç…";}
inline const wchar_t* msg_today_and_last_7_days(){return english()?L"Today and last 7 days…":L"Bugün ve son 7 gün…";}
inline const wchar_t* msg_memory_use_applications(){return english()?L"Memory use · Applications…":L"Bellek kullanımı · Uygulamalar…";}
inline const wchar_t* msg_turn_wi_fi_on_or_off(){return english()?L"Turn Wi-Fi on or off…":L"Wi-Fi aç / kapat…";}
inline const wchar_t* msg_turn_bluetooth_on_or_off(){return english()?L"Turn Bluetooth on or off…":L"Bluetooth aç / kapat…";}
inline const wchar_t* msg_system_controls(){return english()?L"System controls":L"Sistem denetimleri";}
inline const wchar_t* msg_copy_all_screens_3_sec(){return english()?L"Copy all screens (3 sec)":L"Tüm ekranları panoya kopyala (3 sn)";}
inline const wchar_t* msg_copy_visible_foreground_bounds_3_sec(){return english()?L"Copy visible foreground bounds (3 sec)":L"Aktif pencerenin görünür alanını panoya kopyala (3 sn)";}
inline const wchar_t* msg_select_region_windows_snipping_tool(){return english()?L"Select region · Windows Snipping Tool":L"Alan seç · Windows Ekran Alıntısı Aracı";}
inline const wchar_t* msg_screenshot(){return english()?L"Screenshot":L"Ekran görüntüsü";}
inline const wchar_t* msg_expand_on_hover_alt(){return english()?L"Expand on hover":L"Fareyle genişlet";}
inline const wchar_t* msg_next_player_automatic(){return english()?L"Next player / automatic":L"Sonraki oynatıcı / otomatik";}
inline const wchar_t* msg_previous_track(){return english()?L"Previous track":L"Önceki parça";}
inline const wchar_t* msg_play_pause(){return english()?L"Play / pause":L"Oynat / Duraklat";}
inline const wchar_t* msg_next_track(){return english()?L"Next track":L"Sonraki parça";}
inline const wchar_t* msg_clipboard_history_encrypted_text_pins(){return english()?L"Clipboard history (encrypted text pins)":L"Pano geçmişi (sabit metinler şifreli)";}
inline const wchar_t* msg_clipboard_history_memory_only(){return english()?L"Clipboard history (memory only)":L"Pano geçmişi (yalnızca bellek)";}
inline const wchar_t* msg_run_at_sign_in_alt(){return english()?L"Run at sign-in":L"Windows ile başlat";}
inline const wchar_t* msg_clear_shelf(){return english()?L"Clear shelf":L"Dosya rafını temizle";}
inline const wchar_t* msg_exit(){return english()?L"Exit":L"Çıkış";}
inline const wchar_t* msg_all_day(){return english()?L"All day":L"Tüm gün";}
inline const wchar_t* msg_cancel(){return english()?L"Cancel":L"İptal";}
inline const wchar_t* msg_add(){return english()?L"Add":L"Ekle";}
inline const wchar_t* msg_import_ics(){return english()?L"Import ICS…":L"ICS al…";}
inline const wchar_t* msg_example_drink_water_in_10_min(){return english()?L"Example: drink water in 10 min":L"Örnek: 10 dakika sonra su iç";}
inline const wchar_t* modules(){return english()?L"Modules":L"Modüller";}
inline const wchar_t* module_help(){return english()?L"Disabling a service stops its worker. Related controls and notifications become unavailable.":L"Bir servisi kapatmak iş parçacığını durdurur. İlgili denetimler ve bildirimler kullanılamaz.";}
}
