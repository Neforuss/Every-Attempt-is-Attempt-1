# Every Attempt is Attempt 1

Geode mod for Geometry Dash. Every attempt starts like the first one: the player slides in from off-screen instead of the bumped-up respawn.

| | |
|---|---|
| GD | 2.2081 (Geode 5.11.2), 2.2091 (Geode 6.1.0) |
| Platforms | Windows, Android; macOS/iOS build via CI |

## Download
[`dist/`](dist) (or Releases): pick the `.geode` matching your GD version → `<GD folder>/geode/mods/`.

## How it works
GD clamps the camera's left edge (internal flag `m_unk322a`) only on the first attempt, so the player spawns off-screen and slides in. The mod sets that flag after every reset (`GJBaseGameLayer::resetLevelVariables`). `m_freezeStartCamera` is left alone so the music still resets on respawn.

## Settings
| Setting | Default |
|---|---|
| Enabled | on |
| Apply in Practice Mode | on |
| Apply in Platformer Levels | off |

## Build
```
geode build
```

## License
MIT
