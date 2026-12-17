-- ORISON — Neovim colorscheme
-- Install at ~/.config/nvim/colors/orison.lua
-- Activate with: vim.cmd.colorscheme("orison")

vim.cmd("highlight clear")
if vim.fn.exists("syntax_on") == 1 then vim.cmd("syntax reset") end
vim.g.colors_name = "orison"
vim.o.termguicolors = true
vim.o.background = "dark"

local c = {
  void="#080705", black="#0b0907", panel="#100d0a", panel_strong="#0a0504",
  ink="#090202", amber="#a12b3b", amber_hot="#b04f3f", amber_soft="#a1695f",
  ivory="#977e77", fg="#886d67", muted="#624441", faded="#795550",
  -- A wider syntax palette, chosen to complement the amber UI:
  green="#91b982", green_bright="#afd19a",
  blue="#86a9dc", blue_bright="#a6bee8", cyan="#79b8cf",
  violet="#b49bd5", pink="#d39bb2", coral="#df8b78", yellow="#d9c477",
  keyword="#a12b3b", type="#b04f3f", attribute="#a1695f",
  rust="#77004f", danger="#a95675", selection="#1f0c0c",
  border="#331717", cursor="#b04f3f",
}

local function hl(group, opts) vim.api.nvim_set_hl(0, group, opts) end

-- Editor chrome stays Orison-black and amber.
hl("Normal", {fg=c.fg,bg="NONE"})
hl("NormalNC", {fg=c.fg,bg="NONE"})
hl("NormalFloat", {fg=c.fg,bg=c.panel_strong})
hl("FloatBorder", {fg=c.muted,bg=c.panel_strong})
hl("FloatTitle", {fg=c.amber_hot,bg=c.panel_strong,bold=true})
hl("SignColumn", {fg=c.muted,bg="NONE"})
hl("EndOfBuffer", {fg=c.panel,bg="NONE"})
hl("Cursor", {fg=c.void,bg=c.cursor})
hl("CursorLine", {bg="NONE"}) -- subtle line tint; remove this bg for a fully transparent cursor line
hl("CursorColumn", {bg="NONE"}) -- subtle column tint
hl("CursorLineNr", {fg=c.amber_hot,bold=true})
hl("LineNr", {fg="#542e2b"})
hl("ColorColumn", {bg="NONE"})
hl("Visual", {bg=c.selection})
hl("Search", {fg=c.ink,bg=c.amber_hot})
hl("IncSearch", {fg=c.ink,bg=c.amber,bold=true})
hl("CurSearch", {fg=c.ink,bg=c.amber,bold=true})
hl("MatchParen", {fg=c.amber_hot,underline=true,bold=true})
hl("WinSeparator", {fg="#420e13"})
hl("VertSplit", {fg="#420e13"})
hl("Folded", {fg=c.muted,bg=c.panel})
hl("FoldColumn", {fg=c.faded,bg=c.void})
hl("Title", {fg=c.ivory,bold=true})
hl("Directory", {fg=c.cyan})
hl("NonText", {fg="#331717"})
hl("Whitespace", {fg="#210e0f"})
hl("SpecialKey", {fg="#4c2424"})
hl("Conceal", {fg=c.faded})
hl("ErrorMsg", {fg=c.coral,bold=true})
hl("WarningMsg", {fg=c.yellow,bold=true})
hl("Question", {fg=c.green_bright})
hl("MoreMsg", {fg=c.green})
hl("SpellBad", {undercurl=true,sp=c.coral})
hl("SpellCap", {undercurl=true,sp=c.blue})
hl("SpellLocal", {undercurl=true,sp=c.teal})
hl("SpellRare", {undercurl=true,sp=c.violet})

-- Statusline, tabs, and completion menus
hl("StatusLine", {fg=c.ivory,bg=c.panel_strong})
hl("StatusLineNC", {fg=c.muted,bg=c.panel})
hl("TabLine", {fg=c.muted,bg=c.panel})
hl("TabLineFill", {bg="NONE"})
hl("TabLineSel", {fg=c.ink,bg=c.amber,bold=true})
hl("Pmenu", {fg=c.fg,bg=c.panel_strong})
hl("PmenuSel", {fg=c.ivory,bg=c.selection,bold=true})
hl("PmenuKind", {fg=c.cyan,bg=c.panel_strong})
hl("PmenuKindSel", {fg=c.cyan,bg=c.selection,bold=true})
hl("PmenuExtra", {fg=c.muted,bg=c.panel_strong})
hl("PmenuExtraSel", {fg=c.faded,bg=c.selection})
hl("PmenuSbar", {bg=c.panel})
hl("PmenuThumb", {bg=c.muted})

-- Traditional syntax groups
hl("Comment", {fg=c.muted,italic=true})
hl("Constant", {fg=c.violet})
hl("String", {fg=c.green})
hl("Character", {fg=c.green_bright})
hl("Number", {fg=c.violet})
hl("Boolean", {fg=c.yellow,bold=true})
hl("Float", {fg=c.violet})
hl("Identifier", {fg=c.fg})
hl("Function", {fg=c.blue})
hl("Statement", {fg=c.keyword})
hl("Conditional", {fg=c.keyword})
hl("Repeat", {fg=c.keyword})
hl("Label", {fg=c.pink})
hl("Operator", {fg=c.faded})
hl("Keyword", {fg=c.keyword,bold=true})
hl("Exception", {fg=c.coral,bold=true})
hl("PreProc", {fg=c.pink})
hl("Include", {fg=c.amber_hot,bold=true})
hl("Define", {fg=c.pink})
hl("Macro", {fg=c.pink})
hl("PreCondit", {fg=c.pink})
hl("Type", {fg=c.type})
hl("StorageClass", {fg=c.keyword,italic=true})
hl("Structure", {fg=c.type})
hl("Typedef", {fg=c.type,italic=true})
hl("Special", {fg=c.cyan})
hl("SpecialChar", {fg=c.yellow})
hl("Tag", {fg=c.pink})
hl("Delimiter", {fg=c.faded})
hl("Debug", {fg=c.coral})
hl("Todo", {fg=c.ink,bg=c.yellow,bold=true})
hl("Error", {fg=c.coral,bold=true})

-- Tree-sitter captures (Neovim 0.9+, most granular captures in 0.10+)
hl("@comment", {link="Comment"})
hl("@comment.todo", {fg=c.ink,bg=c.yellow,bold=true})
hl("@variable", {fg=c.fg})
hl("@variable.builtin", {fg=c.violet,italic=true})
hl("@variable.parameter", {fg=c.faded,italic=true})
hl("@variable.member", {fg=c.cyan})
hl("@constant", {fg=c.violet})
hl("@constant.builtin", {fg=c.yellow})
hl("@constant.macro", {fg=c.pink})
hl("@module", {fg=c.cyan})
hl("@module.builtin", {fg=c.blue,italic=true})
hl("@string", {fg=c.green})
hl("@string.documentation", {fg=c.green,italic=true})
hl("@string.escape", {fg=c.yellow,bold=true})
hl("@string.regexp", {fg=c.pink})
hl("@string.special", {fg=c.cyan})
hl("@character", {fg=c.green_bright})
hl("@character.special", {fg=c.yellow})
hl("@number", {fg=c.violet})
hl("@boolean", {fg=c.yellow,bold=true})
hl("@float", {fg=c.violet})
hl("@function", {fg=c.blue})
hl("@function.call", {fg=c.blue})
hl("@function.builtin", {fg=c.blue_bright})
hl("@function.method", {fg=c.blue})
hl("@function.method.call", {fg=c.blue})
hl("@constructor", {fg=c.blue,bold=true})
hl("@operator", {fg=c.faded})
hl("@keyword", {fg=c.keyword,bold=true})
hl("@keyword.function", {fg=c.keyword})
hl("@keyword.return", {fg=c.keyword,bold=true})
hl("@keyword.operator", {fg=c.pink})
hl("@keyword.conditional", {fg=c.keyword,bold=true})
hl("@keyword.repeat", {fg=c.keyword,bold=true})
hl("@keyword.import", {fg=c.keyword,bold=true})
hl("@keyword.exception", {fg=c.coral,bold=true})
hl("@keyword.directive", {fg=c.pink})
hl("@conditional", {fg=c.keyword,bold=true})
hl("@repeat", {fg=c.keyword,bold=true})
hl("@exception", {fg=c.coral,bold=true})
hl("@type", {fg=c.type})
hl("@type.builtin", {fg=c.type,italic=true})
hl("@type.definition", {fg=c.type,bold=true})
hl("@type.qualifier", {fg=c.amber})
hl("@attribute", {fg=c.attribute})
hl("@attribute.builtin", {fg=c.attribute,italic=true})
hl("@property", {fg=c.cyan})
hl("@field", {fg=c.cyan})
hl("@punctuation", {fg=c.faded})
hl("@punctuation.bracket", {fg=c.faded})
hl("@punctuation.delimiter", {fg=c.muted})
hl("@punctuation.special", {fg=c.pink})
hl("@tag", {fg=c.pink,bold=true})
hl("@tag.builtin", {fg=c.pink})
hl("@tag.attribute", {fg=c.cyan})
hl("@tag.delimiter", {fg=c.muted})
hl("@markup.heading", {fg=c.amber_hot,bold=true})
hl("@markup.heading.1", {fg=c.amber_hot,bold=true})
hl("@markup.heading.2", {fg=c.cyan,bold=true})
hl("@markup.heading.3", {fg=c.cyan,bold=true})
hl("@markup.strong", {fg=c.ivory,bold=true})
hl("@markup.italic", {fg=c.pink,italic=true})
hl("@markup.strikethrough", {fg=c.muted,strikethrough=true})
hl("@markup.link", {fg=c.cyan,underline=true})
hl("@markup.link.url", {fg=c.cyan,underline=true})
hl("@markup.raw", {fg=c.green})
hl("@markup.list", {fg=c.amber})
hl("@markup.quote", {fg=c.muted,italic=true})
hl("@diff.plus", {fg=c.green})
hl("@diff.minus", {fg=c.coral})
hl("@diff.delta", {fg=c.yellow})

-- LSP semantic tokens
hl("@lsp.type.class", {fg=c.type,bold=true})
hl("@lsp.type.enum", {fg=c.type})
hl("@lsp.type.interface", {fg=c.type,italic=true})
hl("@lsp.type.struct", {fg=c.type})
hl("@lsp.type.type", {fg=c.type,bold=true})
hl("@lsp.type.typeParameter", {fg=c.violet,italic=true})
hl("@lsp.type.namespace", {fg=c.cyan})
hl("@lsp.type.enumMember", {fg=c.violet})
hl("@lsp.type.function", {fg=c.blue})
hl("@lsp.type.method", {fg=c.blue})
hl("@lsp.type.macro", {fg=c.pink})
hl("@lsp.type.decorator", {fg=c.attribute})
hl("@lsp.type.parameter", {fg=c.faded,italic=true})
hl("@lsp.type.property", {fg=c.cyan})
hl("@lsp.type.variable", {fg=c.fg})
hl("@lsp.type.keyword", {fg=c.keyword,bold=true})
hl("@lsp.type.comment", {fg=c.muted,italic=true})
hl("@lsp.type.operator", {fg=c.faded})

-- Diagnostics and inline diagnostic backgrounds
hl("DiagnosticError", {fg=c.coral})
hl("DiagnosticWarn", {fg=c.yellow})
hl("DiagnosticInfo", {fg=c.cyan})
hl("DiagnosticHint", {fg=c.cyan})
hl("DiagnosticOk", {fg=c.green})
hl("DiagnosticVirtualTextError", {fg=c.coral,bg="#0d0207"})
hl("DiagnosticVirtualTextWarn", {fg=c.yellow,bg="#100403"})
hl("DiagnosticVirtualTextInfo", {fg=c.cyan,bg="#0b1519"})
hl("DiagnosticVirtualTextHint", {fg=c.cyan,bg="#0a1714"})
hl("DiagnosticUnderlineError", {undercurl=true,sp=c.coral})
hl("DiagnosticUnderlineWarn", {undercurl=true,sp=c.yellow})
hl("DiagnosticUnderlineInfo", {undercurl=true,sp=c.cyan})
hl("DiagnosticUnderlineHint", {undercurl=true,sp=c.teal})

-- Diff / Git
hl("DiffAdd", {fg=c.green_bright,bg="#10180d"})
hl("DiffChange", {fg=c.yellow,bg="#100402"})
hl("DiffDelete", {fg=c.coral,bg="#0d0207"})
hl("DiffText", {fg=c.ivory,bg=c.selection,bold=true})
hl("GitSignsAdd", {fg=c.green})
hl("GitSignsChange", {fg=c.yellow})
hl("GitSignsDelete", {fg=c.coral})
hl("GitSignsCurrentLineBlame", {fg=c.muted,italic=true})

-- Telescope, WhichKey, explorers, completion
hl("TelescopeNormal", {fg=c.fg,bg=c.panel_strong})
hl("TelescopeBorder", {fg=c.muted,bg=c.panel_strong})
hl("TelescopePromptNormal", {fg=c.fg,bg=c.panel})
hl("TelescopePromptBorder", {fg=c.amber,bg=c.panel})
hl("TelescopeSelection", {fg=c.ivory,bg=c.selection})
hl("TelescopeSelectionCaret", {fg=c.amber_hot,bg=c.selection})
hl("TelescopeMatching", {fg=c.cyan,bold=true})
hl("TelescopeTitle", {fg=c.amber_hot,bold=true})
hl("WhichKey", {fg=c.amber_hot})
hl("WhichKeyGroup", {fg=c.cyan})
hl("WhichKeyDesc", {fg=c.fg})
hl("WhichKeySeparator", {fg=c.muted})
hl("WhichKeyValue", {fg=c.green})
hl("NvimTreeNormal", {fg=c.fg,bg="NONE"})
hl("NvimTreeWinSeparator", {fg=c.border,bg="NONE"})
hl("NvimTreeFolderName", {fg=c.cyan})
hl("NvimTreeOpenedFolderName", {fg=c.amber_hot,bold=true})
hl("NvimTreeRootFolder", {fg=c.amber,bold=true})
hl("NvimTreeGitNew", {fg=c.green})
hl("NvimTreeGitDirty", {fg=c.yellow})
hl("NvimTreeGitDeleted", {fg=c.coral})
hl("NeoTreeNormal", {fg=c.fg,bg="NONE"})
hl("NeoTreeDirectoryName", {fg=c.cyan})
hl("NeoTreeGitAdded", {fg=c.green})
hl("NeoTreeGitModified", {fg=c.yellow})
hl("NeoTreeGitDeleted", {fg=c.coral})
hl("CmpItemKindFunction", {fg=c.blue})
hl("CmpItemKindMethod", {fg=c.blue})
hl("CmpItemKindClass", {fg=c.type})
hl("CmpItemKindInterface", {fg=c.type})
hl("CmpItemKindVariable", {fg=c.fg})
hl("CmpItemKindProperty", {fg=c.cyan})
hl("CmpItemKindKeyword", {fg=c.keyword})
hl("CmpItemKindConstant", {fg=c.violet})
hl("CmpItemKindSnippet", {fg=c.green})
hl("CmpItemKindText", {fg=c.green})
hl("CmpItemKindEnum", {fg=c.blue})
hl("CmpItemKindStruct", {fg=c.blue})
hl("CmpItemKindEvent", {fg=c.pink})
hl("CmpItemKindOperator", {fg=c.faded})
hl("CmpItemKindTypeParameter", {fg=c.type})

-- Terminal ANSI colors use the same syntax roles.
vim.g.terminal_color_0  = c.black
vim.g.terminal_color_1  = c.coral
vim.g.terminal_color_2  = c.green
vim.g.terminal_color_3  = c.yellow
vim.g.terminal_color_4  = c.blue
vim.g.terminal_color_5  = c.violet
vim.g.terminal_color_6  = c.cyan
vim.g.terminal_color_7  = c.fg
vim.g.terminal_color_8  = c.muted
vim.g.terminal_color_9  = c.danger
vim.g.terminal_color_10 = c.green_bright
vim.g.terminal_color_11 = c.amber_hot
vim.g.terminal_color_12 = "#b5c9ff"
vim.g.terminal_color_13 = c.pink
vim.g.terminal_color_14 = c.teal
vim.g.terminal_color_15 = c.ivory

-----------

