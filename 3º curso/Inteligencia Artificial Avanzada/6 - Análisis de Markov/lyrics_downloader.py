import os
import re
import time
from curl_cffi import requests
from lyricsgenius import Genius

# 1. Initialize and Bypass Cloudflare
genius = Genius("EvhFBPz6VBIMc5EVqMKXHr-YhThKuB6TxeePDZXftj9pGSdOt-5zES-Qp_ye0VaY")
genius._session = requests.Session(impersonate="chrome110")

# 2. Configure Settings
genius.verbose = False
genius.remove_section_headers = True
genius.skip_non_songs = True
genius.excluded_terms = ["(Remix)", "(Live)", "(Mixed)", "(FreeStyle)"]
genius.sleep_time = 3
genius.retries = 3

# León Gieco, Gustavo Cerati y Luis Alberto Spinetta
artist_name = "Luis Alberto Spinetta"

print(f"Searching for artist: {artist_name}...")
artist = genius.search_artist(artist_name, max_songs=1)

if artist:
    if hasattr(artist, 'id'):
        artist_id = artist.id
    elif hasattr(artist, '_body'):
        artist_id = artist._body.get('id')
    else:
        artist_id = artist.to_dict().get('id')

    print(f"✅ Found {artist.name} (ID: {artist_id}). Fetching tracklist...")

    folder_name = artist.name.replace('/', '_')
    os.makedirs(folder_name, exist_ok=True)

    # 3. Grab ALL song IDs + URLs using pagination (lightweight)
    page = 1
    all_songs_meta = []

    while page:
        res = genius.artist_songs(artist_id, page=page, per_page=50)
        if res and 'songs' in res:
            for song_meta in res['songs']:
                all_songs_meta.append(song_meta)
            page = res['next_page']
        else:
            break

    print(f"Found {len(all_songs_meta)} total songs. Checking language via full song details...\n")

    # 4. Fetch full song object to read the language field, then filter
    all_songs_data = []
    for i, song_meta in enumerate(all_songs_meta, start=1):
        song_id    = song_meta['id']
        song_title = song_meta['title']
        try:
            # Full song object contains the language field
            full = genius.song(song_id)
            language = full['song'].get('language') if full else None
            lang_label = language if language else 'unknown'
            print(f"  [{i}/{len(all_songs_meta)}] {song_title} — lang={lang_label}")

            if language in ('es', None):
                all_songs_data.append({
                    'title':    song_title,
                    'url':      song_meta['url'],
                    'language': language,
                })
            else:
                print(f"    ⏭️ Skipped (lang={language})")

        except Exception as e:
            print(f"  ⚠️ Could not fetch details for '{song_title}': {e}. Including anyway.")
            all_songs_data.append({
                'title':    song_title,
                'url':      song_meta['url'],
                'language': None,
            })
        time.sleep(1)  # be gentle with the API

    total_songs = len(all_songs_data)
    print(f"\n🎵 {total_songs} songs kept (Spanish or unknown). Starting lyric downloads...\n")

    # 5. Download lyrics directly via URL
    for index, song_data in enumerate(all_songs_data, start=1):
        title      = song_data['title']
        song_url   = song_data['url']
        lang_label = song_data['language'] if song_data['language'] else 'unknown'

        try:
            print(f"Fetching [{lang_label}]: {title} ({index} of {total_songs})...")
            lyrics = genius.lyrics(song_url=song_url)

            if lyrics:
                safe_title = re.sub(r'[\\/*?:"<>|]', '_', title)
                filename   = f"{safe_title} - {artist.name}.txt"
                file_path  = os.path.join(folder_name, filename)

                with open(file_path, 'w', encoding='utf-8') as f:
                    f.write(lyrics)
                print(f"  ✅ Saved.")
            else:
                print(f"  ❌ No lyrics found on the page.")

        except Exception as e:
            print(f"  ⚠️ Network error on '{title}': {e}. Skipping...")
            time.sleep(5)
            continue

    print(f"\n🎉 Finished! All lyrics saved inside the '{folder_name}' folder.")

else:
    print("❌ Could not find the artist.")