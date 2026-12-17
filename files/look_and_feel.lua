local accent_color = "#bd2746"
local accent_dim = "#bd274659"
local accent_glow = "#bd274699"
local accent_glow_dim = "#bd274633"
local void_shadow = "#000000b8"
local void_shadow_dim = "#00000080"
local bg_color = "#050403ff"

hl.config({
    general = {
        gaps_in = 12,
        gaps_out = 22,
        float_gaps = 22,
        border_size = 2,

        col = {
            active_border = accent_color,
            inactive_border = accent_dim,
        },

        resize_on_border = true,
        allow_tearing = false,
        layout = "dwindle",
    },

    decoration = {
        rounding = 0,
        rounding_power = 2.0,
        active_opacity = 1.0,
        inactive_opacity = 1.0,

        shadow = {
            enabled = true,
            range = 18,
            render_power = 3,
            color = accent_glow,
            color_inactive = void_shadow_dim,
        },

        glow = {
            enabled = true,
            range = 14,
            render_power = 3,
            color = void_shadow,
            color_inactive = accent_glow_dim,
        },

        blur = {
            enabled = true,
            size = 5,
            passes = 1,
            ignore_opacity = false,
            noise = 0.03,
            contrast = 0.92,
            brightness = 0.80,
            vibrancy = 0.38,
            vibrancy_darkness = 0.40,
            popups = true,
        },
    },

    animations = {
        enabled = true,
    },
    group = {
        col = {
            border_active = accent_color,
            border_inactive = accent_dim,
        },
        groupbar = {
            enabled = true,
            font_family = "Inter",
            font_size = 11,
            gradients = false,
            text_color = "rgba(ffe3b5ff)",
            col = {
                active = "rgba(ff990024)",
                inactive = "rgba(05040300)",
            },
        },
    },
})

hl.curve("easeOutQuint",   { type = "bezier", points = { {0.23, 1},    {0.32, 1}    } })
hl.curve("easeInOutCubic", { type = "bezier", points = { {0.65, 0.05}, {0.36, 1}    } })
hl.curve("linear",         { type = "bezier", points = { {0, 0},       {1, 1}       } })
hl.curve("almostLinear",   { type = "bezier", points = { {0.5, 0.5},   {0.75, 1}    } })
hl.curve("quick",          { type = "bezier", points = { {0.15, 0},    {0.1, 1}     } })

-- Default springs
hl.curve("easy",           { type = "spring", mass = 1, stiffness = 71.2633, dampening = 15.8273644 })

hl.animation({ leaf = "global",        enabled = true,  speed = 30,   bezier = "default" })
hl.animation({ leaf = "border",        enabled = true,  speed = 5.39, bezier = "easeOutQuint" })
hl.animation({ leaf = "windows",       enabled = true,  speed = 20, spring = "easy" })
hl.animation({ leaf = "windowsIn",     enabled = true,  speed = 4.1,  spring = "easy",         style = "popin 87%" })
hl.animation({ leaf = "windowsOut",    enabled = true,  speed = 1.49, bezier = "linear",       style = "popin 87%" })
hl.animation({ leaf = "fadeIn",        enabled = true,  speed = 1.73, bezier = "almostLinear" })
hl.animation({ leaf = "fadeOut",       enabled = true,  speed = 1.46, bezier = "almostLinear" })
hl.animation({ leaf = "fade",          enabled = true,  speed = 3.03, bezier = "quick" })
hl.animation({ leaf = "layers",        enabled = true,  speed = 3.81, bezier = "easeOutQuint" })
hl.animation({ leaf = "layersIn",      enabled = true,  speed = 4,    bezier = "easeOutQuint", style = "fade" })
hl.animation({ leaf = "layersOut",     enabled = true,  speed = 1.5,  bezier = "linear",       style = "fade" })
hl.animation({ leaf = "fadeLayersIn",  enabled = true,  speed = 1.79, bezier = "almostLinear" })
hl.animation({ leaf = "fadeLayersOut", enabled = true,  speed = 1.39, bezier = "almostLinear" })
hl.animation({ leaf = "workspaces",    enabled = true,  speed = 1.94, bezier = "almostLinear", style = "fade" })
hl.animation({ leaf = "workspacesIn",  enabled = true,  speed = 1.21, bezier = "almostLinear", style = "fade" })
hl.animation({ leaf = "workspacesOut", enabled = true,  speed = 1.94, bezier = "almostLinear", style = "fade" })
hl.animation({ leaf = "zoomFactor",    enabled = true,  speed = 7,    bezier = "quick" })

hl.config({
    dwindle = {
        preserve_split = true, -- You probably want this
    },
})

hl.config({
    master = {
        new_status = "master",
    },
})

hl.config({
    scrolling = {
        fullscreen_on_one_column = true,
    },
    misc = {
        background_color = bg_color,
        force_default_wallpaper = false,
        disable_hyprland_logo = true
    }
})
