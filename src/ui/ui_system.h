/*
File:   ui_layout.h
Author: Taylor Robbins
Date:   02\06\2026
Description:
	** This file serves as the backbone of our Immediate Mode style UI system.
	** This file deals primarily with UI Element registration through the UIELEM macro
	** as well as defining the UiContext where this element tree lives but
	** also houses many other globals that the UI system uses (like keyboard and mouse input).
	** Ultimately this system produces a UiRenderList at the end of each frame
	** the rendering of this list is done in ui_renderer.h.
	** This system is called the "Pig UI" system when differentiating it from things like Clay or Dear ImGui
	** but inside this repository we mostly refer to it as just the "UI System".
	** You must enable BUILD_WITH_PIG_UI for this code to be enabled. This is a temporary measure while we have
	** both Clay and Dear ImGui in the repository. Eventually if we remove one or both of these external
	** libraries, we'll probably make this UI system enabled by default.
*/

#ifndef _UI_SYSTEM_H
#define _UI_SYSTEM_H

#include "base/base_defines_check.h"
#include "base/base_compiler_check.h"
#include "base/base_typedefs.h"
#include "base/base_macros.h"
#include "base/base_assert.h"
#include "base/base_debug_output.h"
#include "mem/mem_arena.h"
#include "mem/mem_scratch.h"
#include "struct/struct_rectangles.h"
#include "struct/struct_vectors.h"
#include "struct/struct_string.h"
#include "struct/struct_var_array.h"
#include "file_fmt/file_fmt_sprite_sheet.h"
#include "os/os_threading.h"
#include "input/input_keyboard.h"
#include "input/input_mouse.h"
#include "input/input_touch.h"
#include "gfx/gfx_texture.h"
#include "gfx/gfx_font.h"
#include "misc/misc_hash.h"
#include "misc/misc_sorting.h"
#include "ui/ui_system_core.h"

#if BUILD_WITH_PIG_UI

// +--------------------------------------------------------------+
// |                           Globals                            |
// +--------------------------------------------------------------+
//TODO: Can't have THREAD_LOCAL and __declspec(dllexport/dllimport)! Is this a problem?
//TODO: Should this be thread local?
#if TARGET_IS_WINDOWS
	#if !PIG_CORE_IMPLEMENTATION
	extern THREAD_LOCAL UiContext* UiCtx;
	#else
	THREAD_LOCAL UiContext* UiCtx = nullptr;
	#endif
#else
	#if !PIG_CORE_IMPLEMENTATION
	extern THREAD_LOCAL UiContext* UiCtx;
	#else
	THREAD_LOCAL UiContext* UiCtx = nullptr;
	#endif
#endif

// +--------------------------------------------------------------+
// |                 Header Function Declarations                 |
// +--------------------------------------------------------------+
#if !PIG_CORE_IMPLEMENTATION
	//CalcUiId pre-declared in ui_system_core.h
	//PrintUiId pre-declared in ui_system_core.h
	bool IsUiElemConfigFieldDefault(const UiElemConfig* configPntr, UiElemConfigField field);
	void SetUiElemConfigField(UiElemConfig* configToPntr, const UiElemConfig* configFromPntr, UiElemConfigField field);
	PIG_CORE_INLINE void SetUiElemConfigFields(UiElemConfig* configToPntr, const UiElemConfig* configFromPntr, u64 fieldBits);
	PIG_CORE_INLINE void SetUiElemConfigFieldsIfDefault(UiElemConfig* configToPntr, const UiElemConfig* configFromPntr, u64 fieldBits);
	void InitUiContext(Arena* arena, UiContext* contextOut);
	PIG_CORE_INLINE UiElement* GetCurrentUiElement();
	PIG_CORE_INLINE UiElement* GetUiElementParent(UiElement* element, uxx ancestorIndex);
	PIG_CORE_INLINE UiElement* GetUiElementChild(UiElement* element, uxx childIndex);
	PIG_CORE_INLINE UiElement* GetUiElementByIdInArray(VarArray* arrayPntr, UiId id, bool matchLocalIds);
	PIG_CORE_INLINE UiElement* GetUiElementByIdInPrevFrame(UiId id, bool matchLocalIds);
	PIG_CORE_INLINE UiElement* GetUiElementById(UiId id, bool matchLocalIds);
	PIG_CORE_INLINE UiElement* GetUiElementAttachParent(UiElement* element);
	
	PIG_CORE_INLINE bool IsUiElementHoveredStrict(UiId id);
	PIG_CORE_INLINE bool IsUiElementHovered(UiId id);
	PIG_CORE_INLINE bool IsCurrentUiElementHoveredStrict();
	PIG_CORE_INLINE bool IsCurrentUiElementHovered();
	PIG_CORE_INLINE bool DidMouseStartClickInsideUiElement(UiId id, MouseBtn mouseBtn);
	PIG_CORE_INLINE bool IsUiElementBeingClicked(UiId id, MouseBtn mouseBtn);
	PIG_CORE_INLINE bool WasUiElementClicked(UiId id, MouseBtn mouseBtn);
	PIG_CORE_INLINE bool DidUiElementClickStart(UiId id, MouseBtn mouseBtn);
	PIG_CORE_INLINE bool IsCurrentUiElementBeingClicked(MouseBtn mouseBtn);
	PIG_CORE_INLINE bool WasCurrentUiElementClicked(MouseBtn mouseBtn);
	PIG_CORE_INLINE bool DidCurrentUiElementClickStart(MouseBtn mouseBtn);
	
	PIG_CORE_INLINE bool IsUiElementBeingTouchedStrict(UiId id);
	PIG_CORE_INLINE bool IsUiElementBeingTouched(UiId id);
	PIG_CORE_INLINE bool IsCurrentUiElementBeingTouchedStrict();
	PIG_CORE_INLINE bool IsCurrentUiElementBeingTouched();
	PIG_CORE_INLINE bool DidTouchStartInsideUiElement(UiId id, uxx touchIndex);
	PIG_CORE_INLINE bool WasUiElementTapped(UiId id);
	PIG_CORE_INLINE bool WasCurrentUiElementTapped(UiId id);
	
	PIG_CORE_INLINE void SetUiElementScroll(UiId elementId, v2 newScroll, v2 newScrollGoto);
	PIG_CORE_INLINE UiElement* CloseUiElement();
	PIG_CORE_INLINE void CloseUiElementMulti(u64 numElements); //mostly useful for DeferBlock
	PIG_CORE_INLINE UiElement* OpenUiElement(UiElemConfig config);
	PIG_CORE_INLINE bool OpenUiElementConditional(UiElemConfig config);
	PIG_CORE_INLINE void SetUiContext(UiContext* context); //this gets set in StartUiFrame too, but it can be useful to set earlier
	PIG_CORE_INLINE UiContext* GetUiCtx();
	void StartUiFrame(UiContext* context, v2 screenSize, Color32 backgroundColor, r32 scale, u64 programTime, r32 elapsedMs, r32 defaultScrollLagConstant, KeyboardState* keyboard, MouseState* mouse, TouchscreenState* touchscreen);
	PIG_CORE_INLINE Str8 GetUiElementQualifiedName(Arena* arena, UiElement* element);
	UiRenderList* GetUiRenderList();
	void EndUiFrame();
#endif

// +--------------------------------------------------------------+
// |                            Macros                            |
// +--------------------------------------------------------------+
//NOTE: In order to get the UIELEM macro to work properly, we need to surround the __VA_ARGS__ in an extra set of curly brackets
//      We can make this valid by defining a Wrapper struct that the curly brackets construct and then just access the config element inside
typedef plex UiElemConfigWrapper UiElemConfigWrapper;
plex UiElemConfigWrapper { UiElemConfig config; };

//TODO: Write a description of these macros and their need
//NOTE: The preprocessor is going to treat the commas inside the designated initializer list as argument separators.
//      For this reasons we do a variadic argument macro and use __VA_ARGS__ as a way to pass all of the designated initializer through
#define UICONFIG(...) (NEW_STRUCT(UiElemConfigWrapper){ __VA_ARGS__ }.config)
#define UIELEM(...) DeferIfBlockCondEnd(OpenUiElementConditional(NEW_STRUCT(UiElemConfigWrapper){ __VA_ARGS__ }.config), CloseUiElement())
// A "leaf" element has no child elements, and therefore doesn't need a scope following the macro
#define UIELEM_LEAF(...) do { if (OpenUiElementConditional(NEW_STRUCT(UiElemConfigWrapper){ __VA_ARGS__ }.config)) { CloseUiElement(); } } while(0)

#define UIEXPANDER_HORI() UIELEM_LEAF({ .sizing={ .width=UI_EXPAND(), .height=UI_FIXED(0) } })
#define UIEXPANDER_VERT() UIELEM_LEAF({ .sizing={ .width=UI_FIXED(0), .height=UI_EXPAND() } })

// +--------------------------------------------------------------+
// |                   Function Implementations                   |
// +--------------------------------------------------------------+
#if PIG_CORE_IMPLEMENTATION

PEXPI UiId CalcUiId(UiId baseId, Str8 idString, uxx index)
{
	UiId result = ZEROED;
	#if TARGET_IS_64BIT
	result.id = FnvHashU64Ex(idString.chars, idString.length, baseId.id);
	if (index != PIG_UI_ID_INDEX_NONE) { result.id = FnvHashU64Ex(&index, sizeof(index), result.id); }
	#else //TARGET_IS_32BIT
	result.id = FnvHashU32Ex(idString.chars, idString.length, baseId.id);
	if (index != PIG_UI_ID_INDEX_NONE) { result.id = FnvHashU32Ex(&index, sizeof(index), result.id); }
	#endif //TARGET_IS_64BIT
	result.str = idString;
	// Whenever we make IDs DURING the UI frame, we allocate the string source from the frameArena to ensure it lives through the UI rendering phase (where we may have debug display of ID strings, or we may print out IDs to stdout)
	if (UiCtx != nullptr && UiCtx->frameArena != nullptr && !IsEmptyStr(result.str) && !IsPntrFromArena(UiCtx->frameArena, result.str.chars))
	{
		result.str = AllocStr8(UiCtx->frameArena, result.str);
	}
	result.index = index;
	return result;
}
PEXPI UiId PrintUiId(UiId baseId, uxx index, const char* formatString, ...)
{
	uxx scratchMark = 0;
	Arena* arena = (UiCtx != nullptr && UiCtx->frameArena != nullptr) ? UiCtx->frameArena : GetScratch(&scratchMark);
	PrintInArenaVa(arena, idStr, idStrLength, formatString);
	AssertMsg(idStrLength >= 0, "Format failed for UI Id being created through PrintUiId (or UiIdPrint/UiIdPrintIndex)");
	UiId result = CalcUiId(baseId, MakeStr8Nt(idStr), index);
	if (UiCtx == nullptr || UiCtx->frameArena == nullptr) { ArenaResetToMark(arena, scratchMark); }
	return result;
}

PEXP bool IsUiElemConfigFieldDefault(const UiElemConfig* configPntr, UiElemConfigField field)
{
	switch (field)
	{
		case UiElemConfigField_Id:                      return (configPntr->id.id == 0);
		case UiElemConfigField_GlobalId:                return (configPntr->globalId == false);
		case UiElemConfigField_Direction:               return (configPntr->direction == UiLayoutDir_Default);
		case UiElemConfigField_SizingTypeX:             return (configPntr->sizing.x.type == UiSizingType_Default);
		case UiElemConfigField_SizingValueX:            return (configPntr->sizing.x.value == 0.0f);
		case UiElemConfigField_SizingTypeY:             return (configPntr->sizing.y.type == UiSizingType_Default);
		case UiElemConfigField_SizingValueY:            return (configPntr->sizing.y.value == 0.0f);
		case UiElemConfigField_DontSizeToImage:         return (configPntr->dontSizeToImage == false);
		case UiElemConfigField_AlignmentX:              return (configPntr->alignment.x == UiAlign_Default);
		case UiElemConfigField_AlignmentY:              return (configPntr->alignment.y == UiAlign_Default);
		case UiElemConfigField_ScrollingX:              return (configPntr->scrolling.x.enabled == false);
		case UiElemConfigField_ScrollingLagX:           return (configPntr->scrolling.x.lag == UI_SCROLL_LAG_DEFAULT);
		case UiElemConfigField_ScrollingY:              return (configPntr->scrolling.y.enabled == false);
		case UiElemConfigField_ScrollingLagY:           return (configPntr->scrolling.y.lag == UI_SCROLL_LAG_DEFAULT);
		case UiElemConfigField_ScrollRelayId:           return (configPntr->scrollRelayId.id == 0);
		case UiElemConfigField_ClipChildren:            return (configPntr->clipChildren == false);
		case UiElemConfigField_Depth:                   return (configPntr->depth == UI_DEPTH_DEFAULT);
		case UiElemConfigField_Color:                   return (configPntr->color.valueU32 == PigUiDefaultColor_Value);
		case UiElemConfigField_ColorRecursive:          return (configPntr->colorRecursive.valueU32 == PigUiDefaultColor_Value);
		case UiElemConfigField_Texture:                 return (configPntr->texture == nullptr);
		case UiElemConfigField_RepeatingTexture:        return (configPntr->repeatingTexture == false);
		case UiElemConfigField_TextureSourceRec:        return AreEqualRec(configPntr->textureSourceRec, Rec_Zero);
		case UiElemConfigField_SpriteSheet:             return (configPntr->spriteSheet == nullptr);
		case UiElemConfigField_SheetCell:               return (configPntr->sheetCell.x == 0 && configPntr->sheetCell.y == 0);
		case UiElemConfigField_InnerPaddingLeft:        return (configPntr->padding.inner.left   == 0.0f);
		case UiElemConfigField_InnerPaddingTop:         return (configPntr->padding.inner.top    == 0.0f);
		case UiElemConfigField_InnerPaddingRight:       return (configPntr->padding.inner.right  == 0.0f);
		case UiElemConfigField_InnerPaddingBottom:      return (configPntr->padding.inner.bottom == 0.0f);
		case UiElemConfigField_OuterPaddingLeft:        return (configPntr->padding.outer.left   == 0.0f);
		case UiElemConfigField_OuterPaddingTop:         return (configPntr->padding.outer.top    == 0.0f);
		case UiElemConfigField_OuterPaddingRight:       return (configPntr->padding.outer.right  == 0.0f);
		case UiElemConfigField_OuterPaddingBottom:      return (configPntr->padding.outer.bottom == 0.0f);
		case UiElemConfigField_ChildPadding:            return (configPntr->padding.child == 0.0f);
		case UiElemConfigField_CornerRadiusTopLeft:     return (configPntr->cornerRadius.topLeft     == 0.0f);
		case UiElemConfigField_CornerRadiusTopRight:    return (configPntr->cornerRadius.topRight    == 0.0f);
		case UiElemConfigField_CornerRadiusBottomRight: return (configPntr->cornerRadius.bottomRight == 0.0f);
		case UiElemConfigField_CornerRadiusBottomLeft:  return (configPntr->cornerRadius.bottomLeft  == 0.0f);
		case UiElemConfigField_BorderThicknessLeft:     return (configPntr->borderThickness.left   == 0.0f);
		case UiElemConfigField_BorderThicknessTop:      return (configPntr->borderThickness.top    == 0.0f);
		case UiElemConfigField_BorderThicknessRight:    return (configPntr->borderThickness.right  == 0.0f);
		case UiElemConfigField_BorderThicknessBottom:   return (configPntr->borderThickness.bottom == 0.0f);
		case UiElemConfigField_BorderColor:             return (configPntr->borderColor.valueU32 == PigUiDefaultColor_Value);
		case UiElemConfigField_BorderDepth:             return (configPntr->borderDepth == 0.0f);
		case UiElemConfigField_FloatingType:            return (configPntr->floating.type == UiFloatingType_Default);
		case UiElemConfigField_FloatingOffsetX:         return (configPntr->floating.offset.x == 0.0f);
		case UiElemConfigField_FloatingOffsetY:         return (configPntr->floating.offset.y == 0.0f);
		case UiElemConfigField_FloatingAttachId:        return (configPntr->floating.attachId.id == 0);
		case UiElemConfigField_FloatingParentSide:      return (configPntr->floating.parentSide == Dir2Ex_None);
		case UiElemConfigField_FloatingElemSide:        return (configPntr->floating.elemSide == Dir2Ex_None);
		case UiElemConfigField_Condition:               return (configPntr->condition == UiConditionType_None);
		case UiElemConfigField_MousePassthrough:        return (configPntr->mousePassthrough == false);
		case UiElemConfigField_StrictHover:             return (configPntr->strictHover == false);
		case UiElemConfigField_Text:                    return IsEmptyStr(configPntr->text);
		case UiElemConfigField_RichText:                return IsEmptyRichStr(configPntr->richText);
		case UiElemConfigField_TextColor:               return (configPntr->textColor.valueU32 == PigUiDefaultColor_Value);
		case UiElemConfigField_TextWrapWidth:           return (configPntr->textWrapWidth == 0.0f);
		case UiElemConfigField_Font:                    return (configPntr->font == nullptr);
		case UiElemConfigField_FontSize:                return (configPntr->fontSize == 0.0f);
		case UiElemConfigField_FontStyle:               return (configPntr->fontStyle == 0);
		case UiElemConfigField_RendererParams:          return true; //TODO: What do we want to do for these?
		case UiElemConfigField_ThemerParams:            return true; //TODO: What do we want to do for these?
		default: DebugAssert(false); return true;
	}
}
PEXP void SetUiElemConfigField(UiElemConfig* configToPntr, const UiElemConfig* configFromPntr, UiElemConfigField field)
{
	switch (field)
	{
		case UiElemConfigField_Id:                      configToPntr->id = configFromPntr->id; break;
		case UiElemConfigField_GlobalId:                configToPntr->globalId = configFromPntr->globalId; break;
		case UiElemConfigField_Direction:               configToPntr->direction = configFromPntr->direction; break;
		case UiElemConfigField_SizingTypeX:             configToPntr->sizing.x.type = configFromPntr->sizing.x.type; break;
		case UiElemConfigField_SizingValueX:            configToPntr->sizing.x.value = configFromPntr->sizing.x.value; break;
		case UiElemConfigField_SizingTypeY:             configToPntr->sizing.y.type = configFromPntr->sizing.y.type; break;
		case UiElemConfigField_SizingValueY:            configToPntr->sizing.y.value = configFromPntr->sizing.y.value; break;
		case UiElemConfigField_DontSizeToImage:         configToPntr->dontSizeToImage = configFromPntr->dontSizeToImage; break;
		case UiElemConfigField_AlignmentX:              configToPntr->alignment.x = configFromPntr->alignment.x; break;
		case UiElemConfigField_AlignmentY:              configToPntr->alignment.y = configFromPntr->alignment.y; break;
		case UiElemConfigField_ScrollingX:              configToPntr->scrolling.x.enabled = configFromPntr->scrolling.x.enabled; break;
		case UiElemConfigField_ScrollingLagX:           configToPntr->scrolling.x.lag = configFromPntr->scrolling.x.lag; break;
		case UiElemConfigField_ScrollingY:              configToPntr->scrolling.y.enabled = configFromPntr->scrolling.y.enabled; break;
		case UiElemConfigField_ScrollingLagY:           configToPntr->scrolling.y.lag = configFromPntr->scrolling.y.lag; break;
		case UiElemConfigField_ScrollRelayId:           configToPntr->scrollRelayId = configFromPntr->scrollRelayId; break;
		case UiElemConfigField_ClipChildren:            configToPntr->clipChildren = configFromPntr->clipChildren; break;
		case UiElemConfigField_Depth:                   configToPntr->depth = configFromPntr->depth; break;
		case UiElemConfigField_Color:                   configToPntr->color = configFromPntr->color; break;
		case UiElemConfigField_ColorRecursive:          configToPntr->colorRecursive = configFromPntr->colorRecursive; break;
		case UiElemConfigField_Texture:                 configToPntr->texture = configFromPntr->texture; break;
		case UiElemConfigField_RepeatingTexture:        configToPntr->repeatingTexture = configFromPntr->repeatingTexture; break;
		case UiElemConfigField_TextureSourceRec:        configToPntr->textureSourceRec = configFromPntr->textureSourceRec; break;
		case UiElemConfigField_SpriteSheet:             configToPntr->spriteSheet = configFromPntr->spriteSheet; break;
		case UiElemConfigField_SheetCell:               configToPntr->sheetCell = configFromPntr->sheetCell; break;
		case UiElemConfigField_InnerPaddingLeft:        configToPntr->padding.inner.left   = configFromPntr->padding.inner.left; break;
		case UiElemConfigField_InnerPaddingTop:         configToPntr->padding.inner.top    = configFromPntr->padding.inner.top; break;
		case UiElemConfigField_InnerPaddingRight:       configToPntr->padding.inner.right  = configFromPntr->padding.inner.right; break;
		case UiElemConfigField_InnerPaddingBottom:      configToPntr->padding.inner.bottom = configFromPntr->padding.inner.bottom; break;
		case UiElemConfigField_OuterPaddingLeft:        configToPntr->padding.outer.left   = configFromPntr->padding.outer.left; break;
		case UiElemConfigField_OuterPaddingTop:         configToPntr->padding.outer.top    = configFromPntr->padding.outer.top; break;
		case UiElemConfigField_OuterPaddingRight:       configToPntr->padding.outer.right  = configFromPntr->padding.outer.right; break;
		case UiElemConfigField_OuterPaddingBottom:      configToPntr->padding.outer.bottom = configFromPntr->padding.outer.bottom; break;
		case UiElemConfigField_ChildPadding:            configToPntr->padding.child = configFromPntr->padding.child; break;
		case UiElemConfigField_CornerRadiusTopLeft:     configToPntr->cornerRadius.topLeft     = configFromPntr->cornerRadius.topLeft; break;
		case UiElemConfigField_CornerRadiusTopRight:    configToPntr->cornerRadius.topRight    = configFromPntr->cornerRadius.topRight; break;
		case UiElemConfigField_CornerRadiusBottomRight: configToPntr->cornerRadius.bottomRight = configFromPntr->cornerRadius.bottomRight; break;
		case UiElemConfigField_CornerRadiusBottomLeft:  configToPntr->cornerRadius.bottomLeft  = configFromPntr->cornerRadius.bottomLeft; break;
		case UiElemConfigField_BorderThicknessLeft:     configToPntr->borderThickness.left   = configFromPntr->borderThickness.left; break;
		case UiElemConfigField_BorderThicknessTop:      configToPntr->borderThickness.top    = configFromPntr->borderThickness.top; break;
		case UiElemConfigField_BorderThicknessRight:    configToPntr->borderThickness.right  = configFromPntr->borderThickness.right; break;
		case UiElemConfigField_BorderThicknessBottom:   configToPntr->borderThickness.bottom = configFromPntr->borderThickness.bottom; break;
		case UiElemConfigField_BorderColor:             configToPntr->borderColor = configFromPntr->borderColor; break;
		case UiElemConfigField_BorderDepth:             configToPntr->borderDepth = configFromPntr->borderDepth; break;
		case UiElemConfigField_FloatingType:            configToPntr->floating.type = configFromPntr->floating.type; break;
		case UiElemConfigField_FloatingOffsetX:         configToPntr->floating.offset.x = configFromPntr->floating.offset.x; break;
		case UiElemConfigField_FloatingOffsetY:         configToPntr->floating.offset.y = configFromPntr->floating.offset.y; break;
		case UiElemConfigField_FloatingAttachId:        configToPntr->floating.attachId = configFromPntr->floating.attachId; break;
		case UiElemConfigField_FloatingParentSide:      configToPntr->floating.parentSide = configFromPntr->floating.parentSide; break;
		case UiElemConfigField_FloatingElemSide:        configToPntr->floating.elemSide = configFromPntr->floating.elemSide; break;
		case UiElemConfigField_Condition:               configToPntr->condition = configFromPntr->condition; break;
		case UiElemConfigField_MousePassthrough:        configToPntr->mousePassthrough = configFromPntr->mousePassthrough; break;
		case UiElemConfigField_StrictHover:             configToPntr->strictHover = configFromPntr->strictHover; break;
		case UiElemConfigField_Text:                    configToPntr->text = configFromPntr->text; break;
		case UiElemConfigField_RichText:                configToPntr->richText = configFromPntr->richText; break;
		case UiElemConfigField_TextColor:               configToPntr->textColor = configFromPntr->textColor; break;
		case UiElemConfigField_TextWrapWidth:           configToPntr->textWrapWidth = configFromPntr->textWrapWidth; break;
		case UiElemConfigField_Font:                    configToPntr->font = configFromPntr->font; break;
		case UiElemConfigField_FontSize:                configToPntr->fontSize = configFromPntr->fontSize; break;
		case UiElemConfigField_FontStyle:               configToPntr->fontStyle = configFromPntr->fontStyle; break;
		case UiElemConfigField_RendererParams:          MyMemCopy(&configToPntr->renderer, &configFromPntr->renderer, sizeof(UiRendererParameters)); break;
		case UiElemConfigField_ThemerParams:            MyMemCopy(&configToPntr->themer, &configFromPntr->themer, sizeof(UiThemerParameters)); break;
		default: DebugAssert(false); break;
	}
}
PEXPI void SetUiElemConfigFields(UiElemConfig* configToPntr, const UiElemConfig* configFromPntr, u64 fieldBits)
{
	for (uxx fIndex = 0; fIndex < UiElemConfigField_Count; fIndex++)
	{
		UiElemConfigField fieldBit = (UiElemConfigField)(1ull << fIndex);
		if (IsFlagSet(fieldBits, fieldBit))
		{
			SetUiElemConfigField(configToPntr, configFromPntr, fieldBit);
		}
	}
}
PEXPI void SetUiElemConfigFieldsIfDefault(UiElemConfig* configToPntr, const UiElemConfig* configFromPntr, u64 fieldBits)
{
	for (uxx fIndex = 0; fIndex < UiElemConfigField_Count; fIndex++)
	{
		UiElemConfigField fieldBit = (UiElemConfigField)(1ull << fIndex);
		if (IsFlagSet(fieldBits, fieldBit))
		{
			if (IsUiElemConfigFieldDefault(configToPntr, fieldBit)) { SetUiElemConfigField(configToPntr, configFromPntr, fieldBit); }
		}
	}
}

//TODO: Add FreeUiContext? We don't usually need it

PEXP void InitUiContext(Arena* arena, UiContext* contextOut)
{
	NotNull(arena);
	NotNull(contextOut);
	ClearPointer(contextOut);
	contextOut->arena = arena;
	InitVarArray(UiElement, &contextOut->elements, arena);
	InitVarArray(UiElement, &contextOut->prevElements, arena);
	InitVarArray(UiPendingScrollSet, &contextOut->pendingScrollSets, arena);
	InitUiThemerRegistry(arena, &contextOut->themers);
}

PEXPI UiElement* GetCurrentUiElement()
{
	DebugAssert(UiCtx != nullptr);
	DebugAssert(UiCtx->frameStarted);
	DebugAssert(UiCtx->currentElementIndex < UiCtx->elements.length);
	return VarArrayGetHard(UiElement, &UiCtx->elements, UiCtx->currentElementIndex);
}

PEXPI UiElement* GetUiElementParent(UiElement* element, uxx ancestorIndex)
{
	DebugNotNull(element);
	UiElement* result = element;
	for (uxx aIndex = 0; aIndex <= ancestorIndex; aIndex++)
	{
		if (result->parentIndex == PIG_UI_INDEX_INVALID) { return nullptr; }
		DebugAssert(result->parentIndex < result->elementIndex);
		result -= (result->elementIndex - result->parentIndex);
	}
	return result;
}
//TODO: We should make this faster, it was the main bottleneck in a long list of items
PEXPI UiElement* GetUiElementChild(UiElement* element, uxx childIndex)
{
	DebugNotNull(element);
	if (childIndex >= element->numChildren) { return nullptr; }
	UiElement* result = element + 1;
	for (uxx cIndex = 0; cIndex < childIndex; cIndex++)
	{
		result += 1 + result->numDescendents;
	}
	return result;
}

PEXPI UiElement* GetUiElementByIdInArray(VarArray* arrayPntr, UiId id, bool matchLocalIds)
{
	VarArrayLoop(arrayPntr, eIndex)
	{
		VarArrayLoopGet(UiElement, element, arrayPntr, eIndex);
		if (element->id.id == id.id) { return element; }
		else if (matchLocalIds && element->config.id.id == id.id) { return element; }
	}
	return nullptr;
}
PEXPI UiElement* GetUiElementByIdInPrevFrame(UiId id, bool matchLocalIds) { DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr); return GetUiElementByIdInArray(&UiCtx->prevElements, id, matchLocalIds); }
PEXPI UiElement* GetUiElementById(UiId id, bool matchLocalIds) { DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr); return GetUiElementByIdInArray(&UiCtx->elements, id, matchLocalIds); }

PEXPI UiElement* GetUiElementAttachParent(UiElement* element)
{
	if (element->config.floating.type == UiFloatingType_Parent) { return GetUiElementParent(element, 0); }
	else if (element->config.floating.type == UiFloatingType_Root) { return VarArrayGetFirst(UiElement, &UiCtx->elements); }
	else if (element->config.floating.type == UiFloatingType_Id)
	{
		UiElement* result = GetUiElementById(element->config.floating.attachId, true);
		AssertMsg(result != nullptr, "Floating element tried to attach to a UI Element that doesn't exist yet. Floating elements must be declared AFTER the element they are attaching to");
		return result;
	}
	else { DebugAssert(false); return nullptr; }
}

PEXPI bool IsUiElementHoveredStrict(UiId id)
{
	DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr);
	return (UiCtx->mouseHoveredId.id == id.id || UiCtx->mouseHoveredLocalId.id == id.id);
}
PEXPI bool IsUiElementHovered(UiId id)
{
	DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr);
	if (UiCtx->mouseHoveredId.id == id.id) { return true; }
	if (UiCtx->mouseHoveredLocalId.id == id.id) { return true; }
	if (UiCtx->mouseHoveredId.id != 0)
	{
		UiElement* hoveredElement = (UiCtx->layoutDone ? GetUiElementById(UiCtx->mouseHoveredId, false) : GetUiElementByIdInPrevFrame(UiCtx->mouseHoveredId, false));
		if (hoveredElement != nullptr && hoveredElement->config.floating.type == UiFloatingType_None)
		{
			UiElement* parent = GetUiElementParent(hoveredElement, 0);
			while (parent != nullptr)
			{
				if (parent->id.id == id.id || parent->config.id.id == id.id) { return true; }
				if (parent->config.floating.type != UiFloatingType_None) { break; }
				parent = GetUiElementParent(parent, 0);
			}
		}
		// else { PrintLine_W("Couldn't find hovered element in %s frame hierarchy!", UiCtx->layoutDone ? "current" : "previous"); }
	}
	return false;
}
PEXPI bool IsCurrentUiElementHoveredStrict()
{
	UiElement* currentUiElement = GetCurrentUiElement();
	NotNull(currentUiElement);
	return IsUiElementHoveredStrict(currentUiElement->id);
}
PEXPI bool IsCurrentUiElementHovered()
{
	UiElement* currentUiElement = GetCurrentUiElement();
	NotNull(currentUiElement);
	return IsUiElementHovered(currentUiElement->id);
}

PEXPI bool DidMouseStartClickInsideUiElement(UiId id, MouseBtn mouseBtn)
{
	DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr);
	Assert(mouseBtn > MouseBtn_None && mouseBtn < MouseBtn_Count);
	if (UiCtx->mouse == nullptr) { return false; }
	if (UiCtx->clickStartHoveredId[mouseBtn].id == 0) { return false; }
	if (UiCtx->clickStartHoveredId[mouseBtn].id == id.id) { return true; }
	if (UiCtx->clickStartHoveredLocalId[mouseBtn].id == id.id) { return true; }
	UiElement* clickedElement = GetUiElementByIdInPrevFrame(UiCtx->clickStartHoveredId[mouseBtn], false);
	if (clickedElement != nullptr && clickedElement->config.floating.type == UiFloatingType_None)
	{
		UiElement* parent = GetUiElementParent(clickedElement, 0);
		while (parent != nullptr)
		{
			if (parent->id.id == id.id || parent->config.id.id == id.id) { return true; }
			if (parent->config.floating.type != UiFloatingType_None) { break; }
			parent = GetUiElementParent(parent, 0);
		}
	}
	return false;
}
PEXPI bool IsUiElementBeingClicked(UiId id, MouseBtn mouseBtn)
{
	DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr);
	Assert(mouseBtn > MouseBtn_None && mouseBtn < MouseBtn_Count);
	if (UiCtx->mouse == nullptr) { return false; }
	if (!IsMouseBtnDown(UiCtx->mouse, nullptr, mouseBtn)) { return false; }
	if (!IsUiElementHovered(id)) { return false; }
	if (DidMouseStartClickInsideUiElement(id, mouseBtn)) { return true; }
	return false;
}
PEXPI bool WasUiElementClicked(UiId id, MouseBtn mouseBtn)
{
	DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr);
	Assert(mouseBtn > MouseBtn_None && mouseBtn < MouseBtn_Count);
	if (UiCtx->mouse == nullptr) { return false; }
	if (!IsMouseBtnReleased(UiCtx->mouse, nullptr, mouseBtn)) { return false; }
	if (!IsUiElementHovered(id)) { return false; }
	if (DidMouseStartClickInsideUiElement(id, mouseBtn)) { return true; }
	return false;
}
PEXPI bool DidUiElementClickStart(UiId id, MouseBtn mouseBtn)
{
	DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr);
	Assert(mouseBtn > MouseBtn_None && mouseBtn < MouseBtn_Count);
	if (UiCtx->mouse == nullptr) { return false; }
	if (!IsMouseBtnPressed(UiCtx->mouse, nullptr, mouseBtn)) { return false; }
	if (IsUiElementHovered(id)) { return true; }
	return false;
}
PEXPI bool IsCurrentUiElementBeingClicked(MouseBtn mouseBtn)
{
	UiElement* currentUiElement = GetCurrentUiElement();
	NotNull(currentUiElement);
	return IsUiElementBeingClicked(currentUiElement->id, mouseBtn);
}
PEXPI bool WasCurrentUiElementClicked(MouseBtn mouseBtn)
{
	UiElement* currentUiElement = GetCurrentUiElement();
	NotNull(currentUiElement);
	return WasUiElementClicked(currentUiElement->id, mouseBtn);
}
PEXPI bool DidCurrentUiElementClickStart(MouseBtn mouseBtn)
{
	UiElement* currentUiElement = GetCurrentUiElement();
	NotNull(currentUiElement);
	return DidUiElementClickStart(currentUiElement->id, mouseBtn);
}


PEXPI bool IsUiElementBeingTouchedStrict(UiId id)
{
	DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr);
	if (UiCtx->touchscreen != nullptr)
	{
		TouchLoop(tIndex)
		{
			TouchLoopGet(UiCtx->touchscreen, touch, tIndex)
			{
				if (UiCtx->touchHoveredId[tIndex].id == id.id) { return true; }
				if (UiCtx->touchHoveredLocalId[tIndex].id == id.id) { return true; }
			}
		}
	}
	return false;
}
PEXPI bool IsUiElementBeingTouched(UiId id)
{
	DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr);
	if (UiCtx->touchscreen != nullptr)
	{
		TouchLoop(tIndex)
		{
			TouchLoopGet(UiCtx->touchscreen, touch, tIndex)
			{
				if (UiCtx->touchHoveredId[tIndex].id == id.id) { return true; }
				if (UiCtx->touchHoveredLocalId[tIndex].id == id.id) { return true; }
				if (UiCtx->touchHoveredId[tIndex].id != 0)
				{
					UiElement* hoveredElement = (UiCtx->layoutDone ? GetUiElementById(UiCtx->touchHoveredId[tIndex], false) : GetUiElementByIdInPrevFrame(UiCtx->touchHoveredId[tIndex], false));
					if (hoveredElement != nullptr && hoveredElement->config.floating.type == UiFloatingType_None)
					{
						UiElement* parent = GetUiElementParent(hoveredElement, 0);
						while (parent != nullptr)
						{
							if (parent->id.id == id.id || parent->config.id.id == id.id) { return true; }
							if (parent->config.floating.type != UiFloatingType_None) { break; }
							parent = GetUiElementParent(parent, 0);
						}
					}
					// else { PrintLine_W("Couldn't find hovered element in %s frame hierarchy!", UiCtx->layoutDone ? "current" : "previous"); }
				}
			}
		}
	}
	return false;
}
PEXPI bool IsCurrentUiElementBeingTouchedStrict()
{
	UiElement* currentUiElement = GetCurrentUiElement();
	NotNull(currentUiElement);
	return IsUiElementBeingTouchedStrict(currentUiElement->id);
}
PEXPI bool IsCurrentUiElementBeingTouched()
{
	UiElement* currentUiElement = GetCurrentUiElement();
	NotNull(currentUiElement);
	return IsUiElementBeingTouched(currentUiElement->id);
}
PEXPI bool DidTouchStartInsideUiElement(UiId id, uxx touchIndex)
{
	UNUSED(id);
	UNUSED(touchIndex);
	AssertMsg(false, "Unimplemented!"); return false; //TODO: Implement me!
}
PEXPI bool WasUiElementTapped(UiId id)
{
	UNUSED(id);
	AssertMsg(false, "Unimplemented!"); return false; //TODO: Implement me!
}
PEXPI bool WasCurrentUiElementTapped(UiId id)
{
	UNUSED(id);
	AssertMsg(false, "Unimplemented!"); return false; //TODO: Implement me!
}

PEXPI void SetUiElementScroll(UiId elementId, v2 newScroll, v2 newScrollGoto)
{
	DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr);
	UiPendingScrollSet* newPendingSet = VarArrayAdd(UiPendingScrollSet, &UiCtx->pendingScrollSets);
	NotNull(newPendingSet);
	ClearPointer(newPendingSet);
	newPendingSet->id = elementId;
	newPendingSet->newScroll = newScroll;
	newPendingSet->newScrollGoto = newScrollGoto;
}

PEXPI UiElement* CloseUiElement()
{
	DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr && UiCtx->frameStarted);
	DebugAssertMsg(UiCtx->currentElementIndex < UiCtx->elements.length, "Tried to close UI element when none was open! UI hierarchy is potentially invalid!");
	if (UiCtx->currentElementIndex >= UiCtx->elements.length) { return nullptr; }
	UiElement* element = VarArrayGetHard(UiElement, &UiCtx->elements, UiCtx->currentElementIndex);
	DebugAssert(element->isOpen);
	element->isOpen = false;
	UiCtx->currentElementIndex = element->parentIndex;
	
	//Multiply config sizing values by UiCtx->scale
	if (element->config.sizing.x.type == UiSizingType_FixedPx || element->config.sizing.x.type == UiSizingType_Expand)
	{
		element->config.sizing.x.value *= UiCtx->scale;
	}
	if (element->config.sizing.y.type == UiSizingType_FixedPx || element->config.sizing.y.type == UiSizingType_Expand)
	{
		element->config.sizing.y.value *= UiCtx->scale;
	}
	element->config.padding.inner.left       *= UiCtx->scale;
	element->config.padding.inner.top        *= UiCtx->scale;
	element->config.padding.inner.right      *= UiCtx->scale;
	element->config.padding.inner.bottom     *= UiCtx->scale;
	element->config.padding.outer.left       *= UiCtx->scale;
	element->config.padding.outer.top        *= UiCtx->scale;
	element->config.padding.outer.right      *= UiCtx->scale;
	element->config.padding.outer.bottom     *= UiCtx->scale;
	element->config.cornerRadius.topLeft     *= UiCtx->scale;
	element->config.cornerRadius.topRight    *= UiCtx->scale;
	element->config.cornerRadius.bottomRight *= UiCtx->scale;
	element->config.cornerRadius.bottomLeft  *= UiCtx->scale;
	element->config.padding.child            *= UiCtx->scale;
	//NOTE: For border thicknesses we want to keep them from going below 1px if the thickness was non-zero at uiScale=1.0
	element->config.borderThickness.left     *= UiCtx->scale; if (element->config.borderThickness.left   > 0.0f && element->config.borderThickness.left   < 1.0f) { element->config.borderThickness.left   = 1.0f; }
	element->config.borderThickness.top      *= UiCtx->scale; if (element->config.borderThickness.top    > 0.0f && element->config.borderThickness.top    < 1.0f) { element->config.borderThickness.top    = 1.0f; }
	element->config.borderThickness.right    *= UiCtx->scale; if (element->config.borderThickness.right  > 0.0f && element->config.borderThickness.right  < 1.0f) { element->config.borderThickness.right  = 1.0f; }
	element->config.borderThickness.bottom   *= UiCtx->scale; if (element->config.borderThickness.bottom > 0.0f && element->config.borderThickness.bottom < 1.0f) { element->config.borderThickness.bottom = 1.0f; }
	
	return element;
}
PEXPI void CloseUiElementMulti(u64 numElements)
{
	for (u64 eIndex = 0; eIndex < numElements; eIndex++) { CloseUiElement(); }
}

//NOTE: This pointer becomes potentially invalid once OpenUiElement is called again, VarArrayAdd semantics
PEXPI UiElement* OpenUiElement(UiElemConfig config)
{
	DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr && UiCtx->frameStarted);
	// DebugAssert(UiCtx->currentElementIndex < UiCtx->elements.length);//TODO: Enable this once we figure out how to allow this ONLY when the root element is getting opened in StartUiFrame
	
	//NOTE: Everything that happens in the first part of this function must be reversable if !allThemersAcceptedElement
	
	UiElement* newElement = VarArrayAdd(UiElement, &UiCtx->elements);
	NotNull(newElement);
	ClearPointer(newElement);
	newElement->elementIndex = (UiCtx->elements.length - 1);
	newElement->parentIndex = UiCtx->currentElementIndex;
	MyMemCopy(&newElement->config, &config, sizeof(UiElemConfig));
	UiElement* parentElement = GetUiElementParent(newElement, 0);
	if (parentElement != nullptr)
	{
		DebugAssert(parentElement->isOpen);
		if (IsEmptyStr(newElement->config.id.str)) { newElement->config.id = UiIdLitIndex(PIG_UI_DEFAULT_ID_STR, parentElement->numChildren); }
		if (newElement->config.globalId) { newElement->id = newElement->config.id; }
		else { newElement->id = CalcUiId(parentElement->id, newElement->config.id.str, newElement->config.id.index); }
		newElement->parentId = parentElement->config.id;
		newElement->treeDepth = (parentElement->treeDepth + 1);
		newElement->siblingIndex = parentElement->numChildren;
		parentElement->numChildren++;
		UiElement* ancestor = parentElement;
		while (ancestor != nullptr)
		{
			ancestor->numDescendents++;
			ancestor = VarArrayGetSoft(UiElement, &UiCtx->elements, ancestor->parentIndex);
		}
	}
	else
	{
		if (IsEmptyStr(newElement->config.id.str)) { newElement->config.id = UiIdLitIndex(PIG_UI_DEFAULT_ID_STR, UiCtx->numTopLevelElements); }
		newElement->id = newElement->config.id; //Top-level IDs are not modified by any base ID
		newElement->treeDepth = 0;
		newElement->siblingIndex = UiCtx->numTopLevelElements;
		UiCtx->numTopLevelElements++;
	}
	
	uxx oldCurrentElementIndex = UiCtx->currentElementIndex;
	UiCtx->currentElementIndex = newElement->elementIndex;
	newElement->isOpen = true;
	
	bool allThemersAcceptedElement = RunUiThemerCallbacks(&UiCtx->themers, UiCtx, newElement);
	if (!allThemersAcceptedElement)
	{
		if (parentElement != nullptr)
		{
			parentElement->numChildren--;
			UiElement* ancestor = parentElement;
			while (ancestor != nullptr)
			{
				ancestor->numDescendents--;
				ancestor = VarArrayGetSoft(UiElement, &UiCtx->elements, ancestor->parentIndex);
			}
		}
		else { UiCtx->numTopLevelElements--; }
		VarArrayRemoveLast(UiElement, &UiCtx->elements);
		UiCtx->currentElementIndex = oldCurrentElementIndex;
		return nullptr;
	}
	
	// If you don't specify depth then we inherit depth from the parent
	if (newElement->config.depth == UI_DEPTH_DEFAULT && parentElement != nullptr)
	{
		newElement->config.depth = parentElement->config.depth;
		if (newElement->config.floating.type != UiFloatingType_None) { newElement->config.depth += PIG_UI_DEFAULT_FLOATING_ELEM_DEPTH_OFFSET; }
	}
	// If you have default sizing parameters and you attached a texture then we copy in the texture dimensions as UiSizingType_Fit
	if (!newElement->config.dontSizeToImage &&
		newElement->config.sizing.x.type == UiSizingType_Default && newElement->config.sizing.y.type == UiSizingType_Default &&
		newElement->config.sizing.x.value == 0.0f && newElement->config.sizing.y.value == 0.0f)
	{
		if (newElement->config.texture != nullptr && !newElement->config.repeatingTexture)
		{
			newElement->config.sizing = UI_FIXED2(
				(r32)newElement->config.texture->width,
				(r32)newElement->config.texture->height
			);
		}
		else if (newElement->config.spriteSheet != nullptr)
		{
			newElement->config.sizing = UI_FIXED2(
				newElement->config.spriteSheet->cellSize.width * UiCtx->scale,
				newElement->config.spriteSheet->cellSize.height * UiCtx->scale
			);
		}
	}
	
	if (newElement->config.floating.type == UiFloatingType_None && parentElement != nullptr)
	{
		parentElement->numNonFloatingChildren++;
	}
	
	if (newElement->config.floating.type != UiFloatingType_None)
	{
		UiElement* attachParent = GetUiElementAttachParent(newElement);
		AssertMsg(attachParent != nullptr, "Could not find floating element attach parent. NOTE: Floating elements must be defined AFTER the element they attach to!");
		newElement->floatDepth = attachParent->floatDepth + 1;
	}
	else
	{
		newElement->floatDepth = (parentElement != nullptr) ? parentElement->floatDepth : 0;
	}
	
	if (newElement->config.colorRecursive.valueU32 != PigUiDefaultColor_Value ||
		(parentElement != nullptr && parentElement->config.colorRecursive.valueU32 != PigUiDefaultColor_Value))
	{
		Color32 parentColorRecursive = (parentElement != nullptr) ? UiConfigColorToActualColor(parentElement->config.colorRecursive) : White;
		newElement->config.colorRecursive = ColorMultSimple(UiConfigColorToActualColor(newElement->config.colorRecursive), parentColorRecursive);
	}
	if (!IsEmptyRichStr(newElement->config.richText) && !IsPntrFromArena(UiCtx->frameArena, newElement->config.richText.fullPiece.str.chars))
	{
		newElement->config.richText = AllocRichStr(UiCtx->frameArena, newElement->config.richText);
	}
	if (!IsEmptyStr(newElement->config.text) && !IsPntrFromArena(UiCtx->frameArena, newElement->config.text.chars))
	{
		newElement->config.text = AllocStr8(UiCtx->frameArena, newElement->config.text);
	}
	
	if (parentElement != nullptr)
	{
		if (parentElement->config.scrolling.x.enabled) { AssertMsg(newElement->config.sizing.x.type != UiSizingType_Expand, "Expand children are not allowed in a scrollable container along the scroll axis"); }
		if (parentElement->config.scrolling.y.enabled) { AssertMsg(newElement->config.sizing.y.type != UiSizingType_Expand, "Expand children are not allowed in a scrollable container along the scroll axis"); }
		if (parentElement->config.scrolling.x.enabled) { AssertMsg(newElement->config.sizing.x.type != UiSizingType_FixedPercent, "Percentage children are not allowed in a scrollable container along the scroll axis"); }
		if (parentElement->config.scrolling.y.enabled) { AssertMsg(newElement->config.sizing.y.type != UiSizingType_FixedPercent, "Percentage children are not allowed in a scrollable container along the scroll axis"); }
	}
	
	if (newElement->config.scrolling.x.enabled || newElement->config.scrolling.y.enabled)
	{
		UiElement* prevFrameElement = GetUiElementByIdInPrevFrame(newElement->id, false);
		if (prevFrameElement != nullptr)
		{
			if (newElement->config.scrolling.x.enabled)
			{
				newElement->scroll.x = prevFrameElement->scroll.x;
				newElement->scrollGoto.x = prevFrameElement->scrollGoto.x;
				newElement->scrollMax.x = prevFrameElement->scrollMax.x;
			}
			if (newElement->config.scrolling.y.enabled)
			{
				newElement->scroll.y = prevFrameElement->scroll.y;
				newElement->scrollGoto.y = prevFrameElement->scrollGoto.y;
				newElement->scrollMax.y = prevFrameElement->scrollMax.y;
			}
		}
	}
	
	newElement->runChildCode = true;
	if (newElement->config.condition != UiConditionType_None)
	{
		newElement->runChildCode = false;
		UiElement* prevFrameElement = GetUiElementByIdInPrevFrame(newElement->id, false);
		if (prevFrameElement != nullptr)
		{
			bool isHovered = (newElement->config.strictHover ? IsUiElementHoveredStrict(newElement->id) : IsUiElementHovered(newElement->id));
			
			switch (newElement->config.condition)
			{
				case UiConditionType_MouseHover:
				{
					newElement->runChildCode = isHovered;
				} break;
				case UiConditionType_MouseLeftClicked:
				{
					if (UiCtx->mouse != nullptr && isHovered)
					{
						newElement->runChildCode = IsMouseBtnReleased(UiCtx->mouse, nullptr, MouseBtn_Left);
					}
				} break;
				case UiConditionType_MouseLeftClickStart:
				{
					if (UiCtx->mouse != nullptr && isHovered)
					{
						newElement->runChildCode = IsMouseBtnPressed(UiCtx->mouse, nullptr, MouseBtn_Left);
					}
				} break;
				case UiConditionType_MouseRightClicked:
				{
					if (UiCtx->mouse != nullptr && isHovered)
					{
						newElement->runChildCode = IsMouseBtnReleased(UiCtx->mouse, nullptr, MouseBtn_Right);
					}
				} break;
				case UiConditionType_MouseRightClickStart:
				{
					if (UiCtx->mouse != nullptr && isHovered)
					{
						newElement->runChildCode = IsMouseBtnPressed(UiCtx->mouse, nullptr, MouseBtn_Right);
					}
				} break;
				case UiConditionType_MouseMiddleClicked:
				{
					if (UiCtx->mouse != nullptr && isHovered)
					{
						newElement->runChildCode = IsMouseBtnReleased(UiCtx->mouse, nullptr, MouseBtn_Middle);
					}
				} break;
				case UiConditionType_MouseMiddleClickStart:
				{
					if (UiCtx->mouse != nullptr && isHovered)
					{
						newElement->runChildCode = IsMouseBtnPressed(UiCtx->mouse, nullptr, MouseBtn_Middle);
					}
				} break;
				
				default: DebugAssertMsg(false, "Unimplemented condition!"); break;
			};
		}
	}
	
	if (!newElement->runChildCode) { CloseUiElement(); }
	return newElement;
}
PEXPI bool OpenUiElementConditional(UiElemConfig config)
{
	UiElement* elementPntr = OpenUiElement(config);
	return (elementPntr != nullptr && elementPntr->runChildCode && elementPntr->isOpen);
}

PEXPI void SetUiContext(UiContext* context)
{
	Assert(context == nullptr || context->arena != nullptr);
	Assert(context == nullptr || UiCtx == nullptr || UiCtx == context);
	UiCtx = context;
}
PEXPI UiContext* GetUiCtx() { return UiCtx; }

PEXP void StartUiFrame(UiContext* context, v2 screenSize, Color32 backgroundColor, r32 scale, u64 programTime, r32 elapsedMs, r32 defaultScrollLagConstant, KeyboardState* keyboard, MouseState* mouse, TouchscreenState* touchscreen)
{
	DebugNotNull(context);
	DebugNotNull(context->arena);
	// NOTE: Normally scratch arenas are reset to their previous location when ScratchEnd is called.
	//       However, since we are sneakily using one of these arenas to guarantee allocations live
	//       until the end of the UI render we need to prevent this resetting behavior.
	//       In order to not cause too much memory bloat we use the last scratch arena, which often
	//       doesn't get used much anyways
	context->frameArena = &scratchArenasArray[NUM_SCRATCH_ARENAS_PER_THREAD-1];
	DebugAssert(context->frameArena->type == ArenaType_StackVirtual || context->frameArena->type == ArenaType_StackPaged);
	DebugAssert(context->arena != context->frameArena);
	FlagSet(context->frameArena->flags, ArenaFlag_DontPop);
	context->frameArenaMark = ArenaGetMark(context->frameArena);
	
	context->screenSize = screenSize;
	context->scale = (scale != 0.0f) ? scale : 1.0f;
	context->programTime = programTime;
	context->elapsedMs = elapsedMs;
	context->defaultScrollLagConstant = ((defaultScrollLagConstant == 0.0f) ? UI_SCROLL_LAG_DEFAULT_CONSTANT : defaultScrollLagConstant);
	context->keyboard = keyboard;
	context->mouse = mouse;
	context->touchscreen = touchscreen;
	
	if (context->hasDoneOneLayout)
	{
		VarArrayExpand(&context->prevElements, context->elements.length);
		VarArrayClear(&context->prevElements);
		UiElement* prevElemsRange = VarArrayAddMulti(UiElement, &context->prevElements, context->elements.length);
		UiElement* elemsRange = VarArrayGetFirst(UiElement, &context->elements);
		MyMemCopy(prevElemsRange, elemsRange, sizeof(UiElement) * context->elements.length);
	}
	VarArrayClear(&context->elements);
	context->numTopLevelElements = 0;
	context->currentElementIndex = PIG_UI_INDEX_INVALID;
	
	UiThemerRegistryStartFrame(&context->themers);
	
	context->layoutDone = false;
	context->frameStarted = true;
	
	Assert(UiCtx == nullptr || UiCtx == context);
	UiCtx = context;
	
	UiElement* rootElement = OpenUiElement(NEW_STRUCT(UiElemConfig){
		.id = UiId_Root,
		.sizing = UI_FIXED2(screenSize.width / context->scale, screenSize.height / context->scale),
		.depth = PIG_UI_ROOT_DEPTH,
		.color = backgroundColor,
	});
	UNUSED(rootElement);
}

PEXPI Str8 GetUiElementQualifiedName(Arena* arena, UiElement* element)
{
	DebugNotNull(element);
	TwoPassStr8Loop(result, arena, false)
	{
		for (uxx depth = 0; depth < element->treeDepth; depth++)
		{
			UiElement* parent = GetUiElementParent(element, (element->treeDepth-1) - depth);
			DebugNotNull(parent);
			TwoPassStr(&result, parent->config.id.str);
			if (parent->config.id.index != PIG_UI_ID_INDEX_NONE) { TwoPassPrint(&result, "[%llu]", parent->config.id.index); }
			TwoPassChar(&result, '.');
		}
		TwoPassStr(&result, element->config.id.str);
		if (element->config.id.index != PIG_UI_ID_INDEX_NONE) { TwoPassPrint(&result, "[%llu]", element->config.id.index); }
		TwoPassStr8LoopEnd(&result);
	}
	return result.str;
}

// +==============================+
// |     UI Layout Algorithm      |
// +==============================+
static void CalcUiElementMinimumAndPreferredOnAxis(UiElement* element, UiElement* parent, bool xAxis)
{
	DebugNotNull(element);
	DebugAssert(parent != nullptr || element->elementIndex == 0); //parent can be null, only for the root element
	bool isThisLayoutDir = (IsUiDirHorizontal(element->config.direction) == xAxis);
	r32 layoutAxisChildPadding = isThisLayoutDir ? ((r32)(element->numNonFloatingChildren > 1 ? element->numNonFloatingChildren-1 : 0) * element->config.padding.child) : 0.0f;
	r32 elemInnerPaddingLrOrTb = (xAxis ? (element->config.padding.inner.left + element->config.padding.inner.right) : (element->config.padding.inner.top + element->config.padding.inner.bottom));
	bool isScrolling = (xAxis ? element->config.scrolling.x.enabled : element->config.scrolling.y.enabled);
	
	r32* minimumSizePntr = (xAxis ? &element->minimumSize.width : &element->minimumSize.height);
	r32* preferredSizePntr = (xAxis ? &element->preferredSize.width : &element->preferredSize.height);
	r32* contentSizePntr = (xAxis ? &element->contentSize.width : &element->contentSize.height);
	
	if (isScrolling) { *contentSizePntr = *minimumSizePntr; }
	
	UiSizingType sizingType = (xAxis ? element->config.sizing.x.type : element->config.sizing.y.type);
	r32 sizingValue = (xAxis ? element->config.sizing.x.value : element->config.sizing.y.value);
	if (sizingType == UiSizingType_FixedPx)
	{
		*minimumSizePntr = sizingValue;
		*preferredSizePntr = sizingValue;
	}
	else if (sizingType == UiSizingType_FixedPercent)
	{
		// NOTE: Nothing special happens here for percentage sizing. We handle this primarily in DistributeSpaceToUiElemChildrenOnAxis
		*minimumSizePntr = elemInnerPaddingLrOrTb + layoutAxisChildPadding;
		*preferredSizePntr = elemInnerPaddingLrOrTb + layoutAxisChildPadding;
	}
	else if (sizingType == UiSizingType_Fit)
	{
		*minimumSizePntr += elemInnerPaddingLrOrTb + layoutAxisChildPadding;
		if (!IsInfiniteOrNanR32(*preferredSizePntr)) { *preferredSizePntr += elemInnerPaddingLrOrTb + layoutAxisChildPadding; }
	}
	else if (sizingType == UiSizingType_Expand)
	{
		if (isScrolling) { *minimumSizePntr = 0; } //Throw away children minimumSize since we will allow scrolling along this axis (also minimumSize got copied into contentSize above)
		*minimumSizePntr += elemInnerPaddingLrOrTb + layoutAxisChildPadding;
		if (*minimumSizePntr < sizingValue) { *minimumSizePntr = sizingValue; }
		*preferredSizePntr = INFINITY;
	}
	else if (sizingType == UiSizingType_TextClip || sizingType == UiSizingType_TextWrap)
	{
		AssertMsg(element->config.font != nullptr, "Text elements must have a font set!");
		AssertMsg(element->numChildren == 0, "Text elements cannot have children!");
		AssertMsg(!isScrolling, "Text elements cannot have scrolling!");
		TextMeasure measure = ZEROED;
		r32 minSize = sizingValue;
		r32 wrapWidth = element->config.textWrapWidth;
		if (!xAxis && sizingType == UiSizingType_TextWrap)
		{
			wrapWidth = element->layoutRec.width+1; //The layoutRec.width is already decided because of the full X-axis sizing pass before Y-axis in UiSystemDoLayout
			if (element->config.textWrapWidth != 0.0f && wrapWidth > element->config.textWrapWidth) { wrapWidth = element->config.textWrapWidth; }
		}
		r32 fontSize = ((element->config.fontSize != 0.0f) ? element->config.fontSize : GetDefaultFontSize(element->config.font));
		if (!IsEmptyRichStr(element->config.richText))
		{
			measure = MeasureRichTextEx(element->config.font, fontSize, element->config.fontStyle, true, wrapWidth, element->config.richText);
		}
		else
		{
			measure = MeasureTextEx(element->config.font, fontSize, element->config.fontStyle, true, wrapWidth, element->config.text);
		}
		
		// Text should always be treated as at least lineHeight tall, even if no characters are being rendered
		if (!xAxis)
		{
			r32 lineHeight = GetFontLineHeight(element->config.font, fontSize, element->config.fontStyle);
			if (measure.logicalRec.height < lineHeight) { measure.logicalRec.height = lineHeight; }
		}
		
		r32 textSize = (xAxis ? measure.logicalRec.x + measure.logicalRec.width : measure.logicalRec.height);
		textSize = CeilR32(textSize);
		if (sizingType == UiSizingType_TextWrap)
		{
			*minimumSizePntr = elemInnerPaddingLrOrTb + (xAxis ? 0 : textSize);
		}
		else if (sizingType == UiSizingType_TextClip)
		{
			*minimumSizePntr = elemInnerPaddingLrOrTb + textSize;
		}
		*preferredSizePntr = elemInnerPaddingLrOrTb + textSize;
		if (minSize > 0) { *minimumSizePntr = MaxR32(minSize, *minimumSizePntr); }
		if (minSize > 0) { *preferredSizePntr = MaxR32(minSize, *preferredSizePntr); }
	}
	else { DebugAssert(false); }
}

static void PropogateMinimumAndPreferredSizeToParentOnAxis(UiElement* element, UiElement* parent, bool xAxis)
{
	DebugNotNull(element);
	DebugAssert(parent != nullptr || element->elementIndex == 0); //parent can be null, only for the root element
	if (parent != nullptr && element->config.floating.type == UiFloatingType_None)
	{
		r32 minimumSize = (xAxis ? element->minimumSize.width : element->minimumSize.height);
		r32 preferredSize = (xAxis ? element->preferredSize.width : element->preferredSize.height);
		
		bool isParentLayoutDir = (IsUiDirHorizontal(parent->config.direction) == xAxis);
		r32 outerPaddingLrOrTb = (xAxis ? (element->config.padding.outer.left + element->config.padding.outer.right) : (element->config.padding.outer.top + element->config.padding.outer.bottom));
		r32* parentMinimumSizePntr = (xAxis ? &parent->minimumSize.width : &parent->minimumSize.height);
		r32* parentPreferredSizePntr = (xAxis ? &parent->preferredSize.width : &parent->preferredSize.height);
		
		if (isParentLayoutDir) { *parentMinimumSizePntr += minimumSize + outerPaddingLrOrTb; }
		else { *parentMinimumSizePntr = MaxR32(*parentMinimumSizePntr, minimumSize + outerPaddingLrOrTb); }
		
		if (!IsInfiniteOrNanR32(*parentPreferredSizePntr))
		{
			if (IsInfiniteOrNanR32(preferredSize)) { *parentPreferredSizePntr = INFINITY; }
			else if (isParentLayoutDir) { *parentPreferredSizePntr += preferredSize + outerPaddingLrOrTb; }
			else { *parentPreferredSizePntr = MaxR32(*parentPreferredSizePntr, preferredSize + outerPaddingLrOrTb); }
		}
	}
}

static void CalculateSizeForFloatingUiElementOnAxis(UiElement* element, bool xAxis)
{
	//TODO: This is a weird subset of the logic that lives in CalculateUiElemSizeOnAxisOnClose and DistributeSpaceToUiElemChildrenOnAxis. Maybe we can merge these better somehow?
	NotNull(element);
	if (element->config.floating.type != UiFloatingType_None)
	{
		r32* minimumSizePntr = (xAxis ? &element->minimumSize.width : &element->minimumSize.height);
		r32* preferredSizePntr = (xAxis ? &element->preferredSize.width : &element->preferredSize.height);
		
		UiElement* attachParent = GetUiElementAttachParent(element);
		DebugNotNull(attachParent);
		r32 attachParentSize = (xAxis ? attachParent->layoutRec.width : attachParent->layoutRec.height);
		
		UiSizingType elemSizingType = (xAxis ? element->config.sizing.x.type : element->config.sizing.y.type);
		r32 elemSizingValue = (xAxis ? element->config.sizing.x.value : element->config.sizing.y.value);
		if (elemSizingType == UiSizingType_FixedPercent)
		{
			*minimumSizePntr = attachParentSize * elemSizingValue; //TODO: This should take outer padding into account
			*preferredSizePntr = *minimumSizePntr;
		}
		else if (elemSizingType == UiSizingType_Expand)
		{
			*minimumSizePntr = attachParentSize;
			if (*minimumSizePntr < elemSizingValue) { *minimumSizePntr = elemSizingValue; }
			*preferredSizePntr = INFINITY;
		}
		
		r32* sizePntr = (xAxis ? &element->layoutRec.width : &element->layoutRec.height);
		*sizePntr = IsInfiniteOrNanR32(*preferredSizePntr) ? *minimumSizePntr : *preferredSizePntr;
	}
}

static void DistributeSpaceToUiElemChildrenOnAxis(UiElement* element, bool xAxis, bool printDebug)
{
	#if !DEBUG_BUILD
	UNUSED(printDebug);
	#endif
	r32* sizePntr = (xAxis ? &element->layoutRec.width : &element->layoutRec.height);
	bool isLayoutDir = (IsUiDirHorizontal(element->config.direction) == xAxis);
	bool isScrolling = (xAxis ? element->config.scrolling.x.enabled : element->config.scrolling.y.enabled);
	// r32 layoutAxisChildPadding = isLayoutDir ? ((r32)(element->numNonFloatingChildren > 1 ? element->numNonFloatingChildren-1 : 0) * element->config.padding.child) : 0.0f;
	r32 elemInnerPaddingLrOrTb = (xAxis ? (element->config.padding.inner.left + element->config.padding.inner.right) : (element->config.padding.inner.top + element->config.padding.inner.bottom));
	// r32 minimumSize = (xAxis ? element->minimumSize.width : element->minimumSize.height);
	// r32 preferredSize = (xAxis ? element->preferredSize.width : element->preferredSize.height);
	r32 innerSize = *sizePntr - elemInnerPaddingLrOrTb;
	
	// Visit all percentage-based children (including floating) and size them according to our decided size
	for (uxx cIndex = 0; cIndex < element->numChildren; cIndex++)
	{
		UiElement* child = GetUiElementChild(element, cIndex);
		if (child->config.floating.type == UiFloatingType_None)
		{
			UiSizingType childSizingType = (xAxis ? child->config.sizing.x.type : child->config.sizing.y.type);
			if (childSizingType == UiSizingType_FixedPercent)
			{
				#if DEBUG_BUILD
				if (isScrolling)
				{
					Str8 fullName = GetUiElementQualifiedName(UiCtx->frameArena, child);
					PrintLine_W("Element \"%.*s\" has percentage sizing on %s-axis which is scrollable", xAxis ? "X" : "Y", StrPrint(fullName));
				}
				#endif //DEBUG_BUILD
				r32 childSizingValue = (xAxis ? child->config.sizing.x.value : child->config.sizing.y.value);
				r32* childMinimumSizePntr = (xAxis ? &child->minimumSize.width : &child->minimumSize.height);
				r32* childPreferredSizePntr = (xAxis ? &child->preferredSize.width : &child->preferredSize.height);
				*childMinimumSizePntr = innerSize * childSizingValue; //TODO: This should take outer padding into account
				*childPreferredSizePntr = *childMinimumSizePntr;
			}
		}
	}
	
	if (isScrolling)
	{
		r32* contentSizePntr = (xAxis ? &element->contentSize.width : &element->contentSize.height);
		r32* scrollMaxPntr = (xAxis ? &element->scrollMax.x : &element->scrollMax.y);
		*contentSizePntr = (isLayoutDir ? (element->config.padding.child * (element->numNonFloatingChildren-1)) : 0.0f);
		for (uxx cIndex = 0; cIndex < element->numChildren; cIndex++)
		{
			UiElement* child = GetUiElementChild(element, cIndex);
			if (child->config.floating.type == UiFloatingType_None)
			{
				r32 childMinimumSize = (xAxis ? child->minimumSize.width : child->minimumSize.height);
				r32 childPreferredSize = (xAxis ? child->preferredSize.width : child->preferredSize.height);
				r32 childOuterPaddingLrOrTb = (xAxis ? (child->config.padding.outer.left + child->config.padding.outer.right) : (child->config.padding.outer.top + child->config.padding.outer.bottom));
				r32* childSizePntr = (xAxis ? &child->layoutRec.width : &child->layoutRec.height);
				AssertMsg(!IsInfiniteOrNanR32(childPreferredSize), "Expand children are not allowed in a scrollable container along the scroll axis");
				*childSizePntr = MaxR32(childMinimumSize, childPreferredSize);
				if (isLayoutDir) { *contentSizePntr += *childSizePntr + childOuterPaddingLrOrTb; }
				else { *contentSizePntr = MaxR32(*contentSizePntr, *childSizePntr + childOuterPaddingLrOrTb); }
			}
		}
		*scrollMaxPntr = MaxR32(0.0f, *contentSizePntr - innerSize);
	}
	else if (isLayoutDir)
	{
		// Copy children's minimumSize into layoutRec.size and track how many want to be bigger and what their total minimum size is
		uxx numGrowableChildren = 0;
		r32 childrenMinimumTotal = elemInnerPaddingLrOrTb + (element->config.padding.child * (element->numNonFloatingChildren-1));
		for (uxx cIndex = 0; cIndex < element->numChildren; cIndex++)
		{
			UiElement* child = GetUiElementChild(element, cIndex);
			if (child->config.floating.type == UiFloatingType_None)
			{
				r32 childMinimumSize = (xAxis ? child->minimumSize.width : child->minimumSize.height);
				r32 childPreferredSize = (xAxis ? child->preferredSize.width : child->preferredSize.height);
				r32 childOuterPaddingLrOrTb = (xAxis ? (child->config.padding.outer.left + child->config.padding.outer.right) : (child->config.padding.outer.top + child->config.padding.outer.bottom));
				r32* childSizePntr = (xAxis ? &child->layoutRec.width : &child->layoutRec.height);
				if (IsInfiniteOrNanR32(childPreferredSize) || childPreferredSize > childMinimumSize) { numGrowableChildren++; }
				*childSizePntr = childMinimumSize;
				childrenMinimumTotal += childMinimumSize + childOuterPaddingLrOrTb;
			}
		}
		
		//TODO: We should probably be rounding to whole pixel values, and figuring out how to distribute remainders amongst n children
		r32 spaceToDistribute = (*sizePntr - childrenMinimumTotal);
		#if DEBUG_BUILD
		if (printDebug)
		{
			Str8 fullName = GetUiElementQualifiedName(UiCtx->frameArena, element);
			PrintLine_D("%.*s has %gpx along %s to distribute amongst %llu/%llu growable child%s",
				StrPrint(fullName),
				spaceToDistribute,
				xAxis ? "X" : "Y",
				numGrowableChildren, element->numChildren, PluralEx(numGrowableChildren, "", "ren")
			);
		}
		#else
		UNUSED(numGrowableChildren);
		#endif //DEBUG_BUILD
		
		if (spaceToDistribute > 0) //grow children
		{
			uxx distRoundIndex = 0;
			while (spaceToDistribute > 0.0f + DEFAULT_R32_TOLERANCE && distRoundIndex < element->numChildren)
			{
				r32 smallestChildSize = INFINITY;
				uxx smallestChildCount = 0;
				r32 secondSmallestChildSize = INFINITY;
				for (uxx cIndex = 0; cIndex < element->numChildren; cIndex++)
				{
					UiElement* child = GetUiElementChild(element, cIndex);
					if (child->config.floating.type == UiFloatingType_None)
					{
						r32 childMinimumSize = (xAxis ? child->minimumSize.width : child->minimumSize.height);
						r32 childPreferredSize = (xAxis ? child->preferredSize.width : child->preferredSize.height);
						r32 childSize = (xAxis ? child->layoutRec.width : child->layoutRec.height);
						// #if DEBUG_BUILD
						// if (printDebug) { PrintLine_D("\t-> Child[%llu] is %g, [%g,%g]", cIndex, childSize, childMinimumSize, childPreferredSize); }
						// #endif
						if (IsInfiniteOrNanR32(childPreferredSize) || (childPreferredSize > childMinimumSize && childSize < childPreferredSize))
						{
							if (IsInfiniteOrNanR32(smallestChildSize) || childSize < smallestChildSize)
							{
								// #if DEBUG_BUILD
								// if (printDebug) { PrintLine_D("\t-> Child[%llu] is new smallest!", cIndex); }
								// #endif
								if (!IsInfiniteOrNanR32(smallestChildSize)) { secondSmallestChildSize = smallestChildSize; }
								if (childPreferredSize < secondSmallestChildSize) { secondSmallestChildSize = childPreferredSize; }
								smallestChildSize = childSize;
								smallestChildCount = 1;
							}
							else if (AreSimilarR32(smallestChildSize, childSize, DEFAULT_R32_TOLERANCE))
							{
								// #if DEBUG_BUILD
								// if (printDebug) { PrintLine_D("\t-> Child[%llu] is same as smallest!", cIndex); }
								// #endif
								if (childPreferredSize < secondSmallestChildSize) { secondSmallestChildSize = childPreferredSize; }
								smallestChildCount++;
							}
							else if (childSize < secondSmallestChildSize)
							{
								// #if DEBUG_BUILD
								// if (printDebug) { PrintLine_D("\t-> Child[%llu] is new second smallest!", cIndex); }
								// #endif
								secondSmallestChildSize = childSize;
							}
						}
						// #if DEBUG_BUILD
						// if (printDebug) { PrintLine_D("\t-> After Child[%llu]: %llux %g (%g)", cIndex, smallestChildCount, smallestChildSize, secondSmallestChildSize); }
						// #endif
					}
				}
				if (smallestChildCount == 0) { break; }
				
				r32 smallestToNextSmallestDiff = (!IsInfiniteOrNanR32(secondSmallestChildSize) && smallestChildCount > 0)
					? (secondSmallestChildSize - smallestChildSize)
					: INFINITY;
				r32 spaceToDistributeThisRound = MinR32(spaceToDistribute, smallestToNextSmallestDiff * (r32)smallestChildCount);
				// #if DEBUG_BUILD
				// if (printDebug) { PrintLine_D("\t[%llu] There are %llu children at %g that can expand to %g. Distributing %g (%g left)...", distRoundIndex, smallestChildCount, smallestChildSize, secondSmallestChildSize, spaceToDistributeThisRound, spaceToDistribute - spaceToDistributeThisRound); }
				// #endif
				if (spaceToDistributeThisRound <= 0.0f) { break; }
				spaceToDistribute -= spaceToDistributeThisRound;
				for (uxx cIndex = 0; cIndex < element->numChildren; cIndex++)
				{
					UiElement* child = GetUiElementChild(element, cIndex);
					if (child->config.floating.type == UiFloatingType_None)
					{
						r32 childMinimumSize = (xAxis ? child->minimumSize.width : child->minimumSize.height);
						r32 childPreferredSize = (xAxis ? child->preferredSize.width : child->preferredSize.height);
						// r32 childOuterPaddingLrOrTb = (xAxis ? (child->config.padding.outer.left + child->config.padding.outer.right) : (child->config.padding.outer.top + child->config.padding.outer.bottom));
						r32* childSizePntr = (xAxis ? &child->layoutRec.width : &child->layoutRec.height);
						if (AreSimilarR32(*childSizePntr, smallestChildSize, DEFAULT_R32_TOLERANCE) &&
							(IsInfiniteOrNanR32(childPreferredSize) || childPreferredSize > childMinimumSize))
						{
							*childSizePntr += (spaceToDistributeThisRound / (r32)smallestChildCount);
						}
					}
				}
				distRoundIndex++;
			}
		}
		else if (spaceToDistribute < 0) //shrink children
		{
			spaceToDistribute = -spaceToDistribute;
			
			uxx distRoundIndex = 0;
			while (spaceToDistribute > 0.0f + DEFAULT_R32_TOLERANCE && distRoundIndex < element->numChildren)
			{
				r32 largestChildSize = 0.0f;
				uxx largestChildCount = 0;
				r32 secondLargestChildSize = 0.0f;
				for (uxx cIndex = 0; cIndex < element->numChildren; cIndex++)
				{
					UiElement* child = GetUiElementChild(element, cIndex);
					if (child->config.floating.type == UiFloatingType_None)
					{
						// r32 childMinimumSize = (xAxis ? child->minimumSize.width : child->minimumSize.height);
						// r32 childPreferredSize = (xAxis ? child->preferredSize.width : child->preferredSize.height);
						r32 childSize = (xAxis ? child->layoutRec.width : child->layoutRec.height);
						// #if DEBUG_BUILD
						// if (printDebug) { PrintLine_D("\t-> Child[%llu] is %g, [%g,%g]", cIndex, childSize, childMinimumSize, childPreferredSize); }
						// #endif
						{
							if (largestChildSize == 0.0f || childSize > largestChildSize)
							{
								// #if DEBUG_BUILD
								// if (printDebug) { PrintLine_D("\t-> Child[%llu] is new largest!", cIndex); }
								// #endif
								if (largestChildSize != 0.0f) { secondLargestChildSize = largestChildSize; }
								largestChildSize = childSize;
								largestChildCount = 1;
							}
							else if (AreSimilarR32(largestChildSize, childSize, DEFAULT_R32_TOLERANCE))
							{
								// #if DEBUG_BUILD
								// if (printDebug) { PrintLine_D("\t-> Child[%llu] is same as largest!", cIndex); }
								// #endif
								largestChildCount++;
							}
							else if (childSize > secondLargestChildSize)
							{
								// #if DEBUG_BUILD
								// if (printDebug) { PrintLine_D("\t-> Child[%llu] is new second largest!", cIndex); }
								// #endif
								secondLargestChildSize = childSize;
							}
						}
						// #if DEBUG_BUILD
						// if (printDebug) { PrintLine_D("\t-> After Child[%llu]: %llux %g (%g)", cIndex, largestChildCount, largestChildSize, secondLargestChildSize); }
						// #endif
					}
				}
				if (largestChildCount == 0) { break; }
				
				r32 largestToNextLargestDiff = (largestChildSize - secondLargestChildSize);
				r32 spaceToDistributeThisRound = MinR32(spaceToDistribute, largestToNextLargestDiff * (r32)largestChildCount);
				// #if DEBUG_BUILD
				// if (printDebug) { PrintLine_D("\t[%llu] There are %llu children at %g that can expand to %g. Distributing %g (%g left)...", distRoundIndex, largestChildCount, largestChildSize, secondSmallestChildSize, spaceToDistributeThisRound, spaceToDistribute - spaceToDistributeThisRound); }
				// #endif
				if (spaceToDistributeThisRound <= 0.0f) { break; }
				spaceToDistribute -= spaceToDistributeThisRound;
				for (uxx cIndex = 0; cIndex < element->numChildren; cIndex++)
				{
					UiElement* child = GetUiElementChild(element, cIndex);
					if (child->config.floating.type == UiFloatingType_None)
					{
						// r32 childMinimumSize = (xAxis ? child->minimumSize.width : child->minimumSize.height);
						// r32 childPreferredSize = (xAxis ? child->preferredSize.width : child->preferredSize.height);
						// r32 childOuterPaddingLrOrTb = (xAxis ? (child->config.padding.outer.left + child->config.padding.outer.right) : (child->config.padding.outer.top + child->config.padding.outer.bottom));
						r32* childSizePntr = (xAxis ? &child->layoutRec.width : &child->layoutRec.height);
						if (AreSimilarR32(*childSizePntr, largestChildSize, DEFAULT_R32_TOLERANCE))
						{
							*childSizePntr -= (spaceToDistributeThisRound / (r32)largestChildCount);
						}
					}
				}
				distRoundIndex++;
			}
		}
	}
	else //sizing in the non-layout direction
	{
		for (uxx cIndex = 0; cIndex < element->numChildren; cIndex++)
		{
			UiElement* child = GetUiElementChild(element, cIndex);
			if (child->config.floating.type == UiFloatingType_None)
			{
				r32 childMinimumSize = (xAxis ? child->minimumSize.width : child->minimumSize.height);
				r32 childPreferredSize = (xAxis ? child->preferredSize.width : child->preferredSize.height);
				r32 childOuterPaddingLrOrTb = (xAxis ? (child->config.padding.outer.left + child->config.padding.outer.right) : (child->config.padding.outer.top + child->config.padding.outer.bottom));
				r32* childSizePntr = (xAxis ? &child->layoutRec.width : &child->layoutRec.height);
				if (IsInfiniteOrNanR32(childPreferredSize) || childPreferredSize > childMinimumSize)
				{
					*childSizePntr = MinR32(innerSize - childOuterPaddingLrOrTb, childPreferredSize);
				}
				else
				{
					*childSizePntr = childMinimumSize;
				}
			}
		}
	}
}

static void UpdateUiElemScrollingOnAxis(UiElement* element, bool xAxis, bool printDebug)
{
	UNUSED(printDebug);
	bool isScrollingOnAxis = (xAxis ? element->config.scrolling.x.enabled : element->config.scrolling.y.enabled);
	if (isScrollingOnAxis)
	{
		r32* scrollPntr = (xAxis ? &element->scroll.x : &element->scroll.y);
		r32* scrollGotoPntr = (xAxis ? &element->scrollGoto.x : &element->scrollGoto.y);
		r32 scrollMax = (xAxis ? element->scrollMax.x : element->scrollMax.y);
		
		VarArrayLoop(&UiCtx->pendingScrollSets, pIndex)
		{
			VarArrayLoopGet(UiPendingScrollSet, pendingScrollSet, &UiCtx->pendingScrollSets, pIndex);
			if (pendingScrollSet->id.id == element->id.id || pendingScrollSet->id.id == element->config.id.id)
			{
				r32 newScroll = (xAxis ? pendingScrollSet->newScroll.x : pendingScrollSet->newScroll.y);
				r32 newScrollGoto = (xAxis ? pendingScrollSet->newScrollGoto.x : pendingScrollSet->newScrollGoto.y);
				if (newScroll >= 0) { *scrollPntr = newScroll; }
				if (newScrollGoto >= 0) { *scrollGotoPntr = newScrollGoto; }
			}
		}
		
		*scrollPntr = ClampR32(*scrollPntr, 0.0f, scrollMax);
		*scrollGotoPntr = ClampR32(*scrollGotoPntr, 0.0f, scrollMax);
		
		r32 scrollDelta = (*scrollGotoPntr - *scrollPntr);
		if (AbsR32(scrollDelta) > UI_SCROLL_GOTO_SNAP_DISTANCE)
		{
			r32 lagConstant = (xAxis ? element->config.scrolling.x.lag : element->config.scrolling.y.lag);
			if (lagConstant == UI_SCROLL_LAG_DEFAULT) { lagConstant = UiCtx->defaultScrollLagConstant; }
			if (lagConstant < 0.0f) { *scrollPntr = *scrollGotoPntr; } //aka UI_SCROLL_LAG_NONE
			else
			{
				#if 1
				*scrollPntr += scrollDelta * (1 - PowR32(e32, -lagConstant * (UiCtx->elapsedMs/1000.0f))); //This is framerate independent
				#else
				*scrollPntr += scrollDelta / lagConstant; //This is framerate dependent
				#endif
				UiCtx->smoothScrollingInProgress = true;
			}
			// PrintLine_D("Scrolling.%s %g->%g", xAxis ? "X" : "Y", *scrollPntr, *scrollGotoPntr);
		}
		else if (*scrollPntr != *scrollGotoPntr)
		{
			*scrollPntr = *scrollGotoPntr;
		}
	}
}

static bool HandleMouseScrollWheelOnAxisAfterUiLayout(bool xAxis, UiElement* element, r32 scrollDelta)
{
	bool handled = false;
	bool isScrollableOnAxis = (xAxis ? element->config.scrolling.x.enabled : element->config.scrolling.y.enabled);
	if (isScrollableOnAxis && scrollDelta != 0.0f)
	{
		r32* scrollGotoPntr = (xAxis ? &element->scrollGoto.x : &element->scrollGoto.y);
		r32 scrollMax = (xAxis ? element->scrollMax.x : element->scrollMax.y);
		*scrollGotoPntr = ClampR32(*scrollGotoPntr - (scrollDelta * UI_SCROLL_WHEEL_MULT), 0.0f, scrollMax); //TODO: Make 35.0f multiplier configurable!
		handled = true;
	}
	return handled;
}

static void TrackMouseInteractionAfterUiLayout()
{
	UiElement* hoveredElement = nullptr;
	if (UiCtx->mouse != nullptr && UiCtx->mouse->isOverWindow)
	{
		VarArrayLoop(&UiCtx->elements, eIndex)
		{
			VarArrayLoopGet(UiElement, element, &UiCtx->elements, eIndex);
			if (!element->config.mousePassthrough && IsInsideRec(element->layoutRec, UiCtx->mouse->position) && IsInsideRec(element->clipRec, UiCtx->mouse->position))
			{
				if (hoveredElement == nullptr ||
					element->config.depth < hoveredElement->config.depth ||
					(element->config.depth == hoveredElement->config.depth && element->elementIndex >= hoveredElement->elementIndex))
				{
					hoveredElement = element;
				}
			}
		}
	}
	UiCtx->mouseHoveredId = (hoveredElement != nullptr) ? hoveredElement->id : UiId_None;
	UiCtx->mouseHoveredLocalId = (hoveredElement != nullptr) ? hoveredElement->config.id : UiId_None;
	// PrintLine_D("Hovering over \"%.*s\"", StrPrint(UiCtx->mouseHoveredId.str));

	for (uxx bIndex = 1; bIndex < MouseBtn_Count; bIndex++)
	{
		MouseBtn mouseBtn = (MouseBtn)bIndex;
		if (UiCtx->clickStartHoveredId[mouseBtn].id != 0 && UiCtx->mouseHoveredId.id != UiCtx->clickStartHoveredId[mouseBtn].id)
		{
			UiCtx->clickStartHoveredId[mouseBtn] = UiId_None;
			UiCtx->clickStartHoveredLocalId[mouseBtn] = UiId_None;
		}
		if (!IsMouseBtnDown(UiCtx->mouse, nullptr, mouseBtn) && !IsMouseBtnReleased(UiCtx->mouse, nullptr, mouseBtn))
		{
			UiCtx->clickStartHoveredId[mouseBtn] = UiId_None;
			UiCtx->clickStartHoveredLocalId[mouseBtn] = UiId_None;
		}
		else if (IsMouseBtnPressed(UiCtx->mouse, nullptr, mouseBtn))
		{
			UiCtx->clickStartHoveredId[mouseBtn] = UiCtx->mouseHoveredId;
			UiCtx->clickStartHoveredLocalId[mouseBtn] = UiCtx->mouseHoveredLocalId;
		}
	}
	
	if (UiCtx->mouse != nullptr)
	{
		if (UiCtx->keyboard == nullptr || (
			!IsKeyboardKeyDown(UiCtx->keyboard, nullptr, Key_Control) &&
			!IsKeyboardKeyDown(UiCtx->keyboard, nullptr, Key_Alt) &&
			!IsKeyboardKeyDown(UiCtx->keyboard, nullptr, Key_Option) &&
			!IsKeyboardKeyDown(UiCtx->keyboard, nullptr, Key_Command) &&
			!IsKeyboardKeyDown(UiCtx->keyboard, nullptr, Key_Windows)))
		{
			UiElement* hoveredAncestor = hoveredElement;
			bool hasRelayed = false;
			bool axisHandled[2] = { (UiCtx->mouse->scrollDelta.x == 0.0f), (UiCtx->mouse->scrollDelta.y == 0.0f) };
			while (hoveredAncestor != nullptr && (!axisHandled[0] || !axisHandled[1]))
			{
				if (hoveredAncestor->config.scrollRelayId.id != 0)
				{
					UiElement* relayElement = GetUiElementByIdInArray(&UiCtx->elements, hoveredAncestor->config.scrollRelayId, true);
					if (relayElement != nullptr) { hoveredAncestor = relayElement; hasRelayed = true; }
				}
				if (hasRelayed || IsUiElementHovered(hoveredAncestor->id))
				{
					//TODO: Set the appropriate handled flag
					if (!axisHandled[0]) { axisHandled[0] = HandleMouseScrollWheelOnAxisAfterUiLayout(true, hoveredAncestor, UiCtx->mouse->scrollDelta.x); }
					if (!axisHandled[1])
					{
						bool verticalScrollDeltaIsHorizontal = false;
						if (UiCtx->keyboard != nullptr && IsKeyboardKeyDown(UiCtx->keyboard, nullptr, Key_Shift)) { verticalScrollDeltaIsHorizontal = true; }
						else if (hoveredAncestor->config.scrolling.x.enabled && !hoveredAncestor->config.scrolling.y.enabled) { verticalScrollDeltaIsHorizontal = true; }
						axisHandled[1] = HandleMouseScrollWheelOnAxisAfterUiLayout(verticalScrollDeltaIsHorizontal, hoveredAncestor, UiCtx->mouse->scrollDelta.y);
					}
				}
				if (hoveredAncestor->config.floating.type != UiFloatingType_None) { break; }
				hoveredAncestor = GetUiElementParent(hoveredAncestor, 0);
			}
		}
	}
}

//TODO: Does this keep the ID active during the frame where the touch is ending? I think that frame might have the touch ID as TOUCH_ID_INVALID
static void TrackTouchInteractionAfterUiLayout()
{
	UiElement* touchedElements[MAX_TOUCH_INPUTS] = ZEROED;
	if (UiCtx->touchscreen != nullptr && UiCtx->touchscreen->numTouches > 0)
	{
		TouchLoop(tIndex)
		{
			const TouchLoopGet(UiCtx->touchscreen, touch, tIndex)
			{
				VarArrayLoop(&UiCtx->elements, eIndex)
				{
					VarArrayLoopGet(UiElement, element, &UiCtx->elements, eIndex);
					if (!element->config.mousePassthrough && IsInsideRec(element->layoutRec, touch->pos) && IsInsideRec(element->clipRec, touch->pos))
					{
						if (touchedElements[tIndex] == nullptr ||
							element->config.depth < touchedElements[tIndex]->config.depth ||
							(element->config.depth == touchedElements[tIndex]->config.depth && element->elementIndex >= touchedElements[tIndex]->elementIndex))
						{
							touchedElements[tIndex] = element;
						}
					}
				}
			}
		}
	}
	
	for (uxx tIndex = 0; tIndex < MAX_TOUCH_INPUTS; tIndex++)
	{
		UiCtx->touchHoveredId[tIndex]      = (touchedElements[tIndex] != nullptr) ? touchedElements[tIndex]->id        : UiId_None;
		UiCtx->touchHoveredLocalId[tIndex] = (touchedElements[tIndex] != nullptr) ? touchedElements[tIndex]->config.id : UiId_None;
		TouchState* touch = &UiCtx->touchscreen->touches[tIndex];
		if (touch->id == TOUCH_ID_INVALID)
		{
			UiCtx->touchStartId[tIndex] = UiId_None;
			UiCtx->touchStartLocalId[tIndex] = UiId_None;
		}
		else if (touch->started)
		{
			UiCtx->touchStartId[tIndex] = UiCtx->touchHoveredId[tIndex];
			UiCtx->touchStartLocalId[tIndex] = UiCtx->touchHoveredLocalId[tIndex];
		}
	}
	
	//TODO: Handle touch movements to move scrollable elements
}

// +==================================================+
// | UiElementPntr_FloatDepthThenElementIndex_Compare |
// +==================================================+
// i32 UiElementPntr_FloatDepthThenElementIndex_Compare(const void* left, const void* right, void* contextPntr)
COMPARE_FUNC_DEF(UiElementPntr_FloatDepthThenElementIndex_Compare)
{
	UNUSED(contextPntr);
	UiElement* leftElement = *((UiElement**)left);
	UiElement* rightElement = *((UiElement**)right);
	if (leftElement->floatDepth > rightElement->floatDepth) { return 1; }
	else if (leftElement->floatDepth < rightElement->floatDepth) { return -1; }
	else if (leftElement->elementIndex > rightElement->elementIndex) { return 1; }
	else if (leftElement->elementIndex < rightElement->elementIndex) { return -1; }
	else { return 0; }
}

static void UiSystemDoLayout()
{
	ScratchBegin2(scratch, UiCtx->arena, UiCtx->frameArena);
	UiCtx->smoothScrollingInProgress = false;
	bool printDebug = IsKeyboardKeyPressed(UiCtx->keyboard, nullptr, Key_T, false);
	// The root element decides it's own final position/size
	// Most elements have their size decided by their parent inside DistributeSpaceToUiElemChildrenOnAxis
	// Floating elements are the only other elements that decide their own position/size
	UiElement* rootElement = VarArrayGetFirst(UiElement, &UiCtx->elements);
	rootElement->layoutRec.topLeft = V2_Zero;
	rootElement->layoutRec.size = UiCtx->screenSize;
	rootElement->clipRec = rootElement->layoutRec;
	
	VarArray sortedElements = ZEROED; //UiElement*
	InitVarArrayWithInitial(UiElement*, &sortedElements, scratch, UiCtx->elements.length);
	UiElement** sortedElementsRange = VarArrayAddMulti(UiElement*, &sortedElements, UiCtx->elements.length);
	VarArrayLoop(&UiCtx->elements, eIndex)
	{
		VarArrayLoopGet(UiElement, element, &UiCtx->elements, eIndex);
		sortedElementsRange[eIndex] = element;
	}
	QuickSortVarArray(UiElement*, &sortedElements, UiElementPntr_FloatDepthThenElementIndex_Compare, nullptr);
	#if DEBUG_BUILD
	if (printDebug)
	{
		PrintLine_D("Sorted %llu elements:", sortedElements.length);
		VarArrayLoop(&sortedElements, eIndex)
		{
			VarArrayLoopGetValue(UiElement*, element, &sortedElements, eIndex);
			Str8 fullName = GetUiElementQualifiedName(scratch, element);
			PrintLine_D("[%llu] \"%.*s\" elementIndex=%llu treeDepth=%llu floatDepth=%llu",
				eIndex,
				StrPrint(fullName),
				element->elementIndex,
				element->treeDepth,
				element->floatDepth
			);
		}
	}
	#endif
	
	//NOTE: Because text wrapping will affect the minimumSize along the Y-axis of text elements based on the
	//      final size given on the X-axis, we have to do both passes of X-axis sizing BEFORE we do Y-axis sizing
	// +================================+
	// | Size X-axis in Bottom-Up order |
	// +================================+
	VarArrayLoop(&sortedElements, eIndex)
	{
		VarArrayLoopGetValueReverse(UiElement*, element, &sortedElements, eIndex);
		// #if DEBUG_BUILD
		// if (printDebug)
		// {
		// 	Str8 fullName = GetUiElementQualifiedName(scratch, element);
		// 	PrintLine_D("Visiting %.*s X-Axis (Min/Preferred Pass)", StrPrint(fullName));
		// }
		// #endif
		UiElement* parent = GetUiElementParent(element, 0);
		CalcUiElementMinimumAndPreferredOnAxis(element, parent, true);
		PropogateMinimumAndPreferredSizeToParentOnAxis(element, parent, true);
	}
	// +======================================+
	// | Distribute X-axis in Top-Down order  |
	// +======================================+
	VarArrayLoop(&sortedElements, eIndex)
	{
		VarArrayLoopGetValue(UiElement*, element, &sortedElements, eIndex);
		// #if DEBUG_BUILD
		// if (printDebug)
		// {
		// 	Str8 fullName = GetUiElementQualifiedName(scratch, element);
		// 	PrintLine_D("Visiting %.*s X-Axis (Distribute Pass)", StrPrint(fullName));
		// }
		// #endif
		if (element->config.floating.type != UiFloatingType_None) { CalculateSizeForFloatingUiElementOnAxis(element, true); }
		element->layoutRec.width = RoundR32(element->layoutRec.width);
		if (element->numChildren > 0)
		{
			#if DEBUG_BUILD
			if (printDebug)
			{
				Str8 fullName = GetUiElementQualifiedName(UiCtx->frameArena, element);
				PrintLine_D("0x%016llX %.*s Sizing X-Axis %llu child%s",
					element->id.id,
					StrPrint(fullName),
					element->numChildren, PluralEx(element->numChildren, "", "ren")
				);
			}
			#endif //DEBUG_BUILD
			DistributeSpaceToUiElemChildrenOnAxis(element, true, printDebug);
			UpdateUiElemScrollingOnAxis(element, true, printDebug);
		}
	}
	
	// +================================+
	// | Size Y-axis in Bottom-Up order |
	// +================================+
	VarArrayLoop(&sortedElements, eIndex)
	{
		VarArrayLoopGetValueReverse(UiElement*, element, &sortedElements, eIndex);
		// #if DEBUG_BUILD
		// if (printDebug)
		// {
		// 	Str8 fullName = GetUiElementQualifiedName(scratch, element);
		// 	PrintLine_D("Visiting %.*s Y-Axis (Min/Preferred Pass)", StrPrint(fullName));
		// }
		// #endif
		UiElement* parent = GetUiElementParent(element, 0);
		CalcUiElementMinimumAndPreferredOnAxis(element, parent, false);
		PropogateMinimumAndPreferredSizeToParentOnAxis(element, parent, false);
	}
	// +======================================+
	// | Distribute Y-axis in Top-Down order  |
	// +======================================+
	VarArrayLoop(&sortedElements, eIndex)
	{
		VarArrayLoopGetValue(UiElement*, element, &sortedElements, eIndex);
		// #if DEBUG_BUILD
		// if (printDebug)
		// {
		// 	Str8 fullName = GetUiElementQualifiedName(scratch, element);
		// 	PrintLine_D("Visiting %.*s Y-Axis (Distribute Pass)", StrPrint(fullName));
		// }
		// #endif
		if (element->config.floating.type != UiFloatingType_None) { CalculateSizeForFloatingUiElementOnAxis(element, false); }
		element->layoutRec.height = RoundR32(element->layoutRec.height);
		if (element->numChildren > 0)
		{
			#if DEBUG_BUILD
			if (printDebug)
			{
				Str8 fullName = GetUiElementQualifiedName(scratch, element);
				PrintLine_D("0x%016llX %.*s Sizing Y-Axis %llu child%s",
					element->id.id,
					StrPrint(fullName),
					element->numChildren, PluralEx(element->numChildren, "", "ren")
				);
			}
			#endif //DEBUG_BUILD
			DistributeSpaceToUiElemChildrenOnAxis(element, false, printDebug);
			UpdateUiElemScrollingOnAxis(element, false, printDebug);
		}
	}
	
	#if DEBUG_BUILD
	if (printDebug)
	{
		VarArrayLoop(&UiCtx->elements, eIndex)
		{
			VarArrayLoopGet(UiElement, element, &UiCtx->elements, eIndex);
			Str8 fullName = GetUiElementQualifiedName(UiCtx->frameArena, element);
			PrintLine_D("0x%016llX %.*s: element=%llu treeDepth=%llu sibling=%llu parent=%llu children=%llu descendents=%llu - sizing[X=%s, Y=%s] minimum(%g,%g) preferred(%g,%g)",
				element->id.id,
				StrPrint(fullName),
				element->elementIndex,
				element->treeDepth,
				element->siblingIndex,
				element->parentIndex,
				element->numChildren,
				element->numDescendents,
				GetUiSizingTypeStr(element->config.sizing.x.type), GetUiSizingTypeStr(element->config.sizing.y.type),
				element->minimumSize.width, element->minimumSize.height,
				element->preferredSize.width, element->preferredSize.height
			);
		}
	}
	#endif //DEBUG_BUILD
	
	// +============================================+
	// | Position Children According to UiLayoutDir |
	// +============================================+
	//TODO: This loop is getting quite large and hard to understand.
	//      Is there someway we could merge the layout direction dependent logic so we can have one bit of logic that works for every direction?
	VarArrayLoop(&sortedElements, eIndex)
	{
		VarArrayLoopGetValue(UiElement*, element, &sortedElements, eIndex);
		
		if (element->config.floating.type != UiFloatingType_None)
		{
			UiElement* attachParent = GetUiElementAttachParent(element);
			DebugNotNull(attachParent);
			v2 parentHalfSize = ScaleV2(attachParent->layoutRec.size, 0.5f);
			v2 elemHalfSize = ScaleV2(element->layoutRec.size, 0.5f);
			v2 parentAttachPos = AddV2(attachParent->layoutRec.topLeft, parentHalfSize);
			v2 parentDirMult = ToV2Fromi(V2iFromDir2Ex(element->config.floating.parentSide));
			v2 elemDirMult = ToV2Fromi(V2iFromDir2Ex(element->config.floating.elemSide));
			parentAttachPos = AddV2(parentAttachPos, MulV2(parentHalfSize, parentDirMult));
			parentAttachPos = SubV2(parentAttachPos, elemHalfSize);
			parentAttachPos = SubV2(parentAttachPos, MulV2(elemHalfSize, elemDirMult));
			parentAttachPos = AddV2(parentAttachPos, element->config.floating.offset);
			element->layoutRec.topLeft = parentAttachPos;
			#if DEBUG_BUILD
			if (printDebug)
			{
				PrintLine_D("Put floating element \"%.*s\" at (%g,%g) from parent \"%.*s\" (%g, %g)+(%g,%g)",
					StrPrint(element->id.str),
					element->layoutRec.x, element->layoutRec.y,
					StrPrint(attachParent->id.str),
					attachParent->layoutRec.x, attachParent->layoutRec.y,
					element->config.floating.offset.x, element->config.floating.offset.y
				);
			}
			#endif
		}
		
		v2 childrenTotalSize = V2_Zero;
		uxx nonFloatingChildIndex = 0;
		for (uxx cIndex = 0; cIndex < element->numChildren; cIndex++)
		{
			UiElement* child = GetUiElementChild(element, cIndex);
			if (child->config.floating.type == UiFloatingType_None)
			{
				v2 childSizeAndPadding = AddV2(child->layoutRec.size, MakeV2(
					child->config.padding.outer.left + child->config.padding.outer.right,
					child->config.padding.outer.top + child->config.padding.outer.bottom
				));
				if (IsUiDirHorizontal(element->config.direction))
				{
					if (nonFloatingChildIndex > 0) { childrenTotalSize.width += element->config.padding.child; }
					childrenTotalSize.width += childSizeAndPadding.width;
					childrenTotalSize.height = MaxR32(childrenTotalSize.height, childSizeAndPadding.height);
				}
				else
				{
					if (nonFloatingChildIndex > 0) { childrenTotalSize.height += element->config.padding.child; }
					childrenTotalSize.width = MaxR32(childrenTotalSize.width, childSizeAndPadding.width);
					childrenTotalSize.height += childSizeAndPadding.height;
				}
				nonFloatingChildIndex++;
			}
		}
		v2 innerSize = SubV2(element->layoutRec.size, MakeV2(
			element->config.padding.inner.left + element->config.padding.inner.right,
			element->config.padding.inner.top + element->config.padding.inner.bottom
		));
		v2 emptySpaceForAlignment = MakeV2(
			MaxR32(0.0f, innerSize.width - childrenTotalSize.width),
			MaxR32(0.0f, innerSize.height - childrenTotalSize.height)
		);
		v2 alignmentOffset = V2_Zero;
		if (IsUiDirHorizontal(element->config.direction))
		{
			if (element->config.alignment.x == UiAlign_Left)   { alignmentOffset.x = emptySpaceForAlignment.x * 0.0f; }
			if (element->config.alignment.x == UiAlign_Center) { alignmentOffset.x = emptySpaceForAlignment.x * 0.5f; }
			if (element->config.alignment.x == UiAlign_Right)  { alignmentOffset.x = emptySpaceForAlignment.x * 1.0f; }
		}
		else
		{
			if (element->config.alignment.y == UiAlign_Top)    { alignmentOffset.y = emptySpaceForAlignment.y * 0.0f; }
			if (element->config.alignment.y == UiAlign_Center) { alignmentOffset.y = emptySpaceForAlignment.y * 0.5f; }
			if (element->config.alignment.y == UiAlign_Bottom) { alignmentOffset.y = emptySpaceForAlignment.y * 1.0f; }
		}
		
		v2 layoutPos = V2_Zero_Const;
		if (element->config.direction == UiLayoutDir_LeftToRight || element->config.direction == UiLayoutDir_TopDown)
		{
			layoutPos = AddV2(element->layoutRec.topLeft, element->config.padding.inner.xy); //XY is alias for (Left,Top)
			layoutPos = AddV2(layoutPos, alignmentOffset);
		}
		else if (element->config.direction == UiLayoutDir_RightToLeft)
		{
			layoutPos = AddV2(element->layoutRec.topLeft, MakeV2(element->layoutRec.width - element->config.padding.inner.right, element->config.padding.inner.top));
			//TODO: How do we take alignmentOffset into account?
		}
		else if (element->config.direction == UiLayoutDir_BottomUp)
		{
			layoutPos = AddV2(element->layoutRec.topLeft, MakeV2(element->config.padding.inner.left, element->layoutRec.height - element->config.padding.inner.bottom));
			//TODO: How do we take alignmentOffset into account?
		}
		else { DebugAssert(false); }
		
		layoutPos = SubV2(layoutPos, element->scroll); //apply scrolling to position of children
		
		bool clipChildren = (element->config.scrolling.x.enabled || element->config.scrolling.y.enabled || element->config.clipChildren);
		for (uxx cIndex = 0; cIndex < element->numChildren; cIndex++)
		{
			UiElement* child = GetUiElementChild(element, cIndex);
			
			if (child->config.floating.type == UiFloatingType_None)
			{
				r32 childPadding = ((cIndex > 0) ? element->config.padding.child : 0.0f);
				if (element->config.direction == UiLayoutDir_LeftToRight) { layoutPos.x += childPadding + child->config.padding.outer.left; }
				if (element->config.direction == UiLayoutDir_TopDown) { layoutPos.y += childPadding + child->config.padding.outer.top; }
				if (element->config.direction == UiLayoutDir_RightToLeft) { layoutPos.x -= child->layoutRec.width + childPadding + child->config.padding.outer.right; }
				if (element->config.direction == UiLayoutDir_BottomUp) { layoutPos.y -= child->layoutRec.height + childPadding + child->config.padding.outer.bottom; }
				
				child->layoutRec.topLeft = layoutPos;
				if (IsUiDirHorizontal(element->config.direction))
				{
					r32 childOuterPaddingTb = (child->config.padding.outer.top + child->config.padding.outer.bottom);
					if (element->config.alignment.y == UiAlign_Center) { child->layoutRec.y += innerSize.height/2 - (child->layoutRec.height + childOuterPaddingTb)/2; }
					else if (element->config.alignment.y == UiAlign_Bottom) { child->layoutRec.y += innerSize.height - (child->layoutRec.height + childOuterPaddingTb); }
					child->layoutRec.y += child->config.padding.outer.top;
				}
				else
				{
					r32 childOuterPaddingLr = (child->config.padding.outer.left + child->config.padding.outer.right);
					if (element->config.alignment.x == UiAlign_Center) { child->layoutRec.x += innerSize.width/2 - (child->layoutRec.width + childOuterPaddingLr)/2; }
					else if (element->config.alignment.x == UiAlign_Left) { child->layoutRec.x += innerSize.width - (child->layoutRec.width + childOuterPaddingLr); }
					child->layoutRec.x += child->config.padding.outer.left;
				}
				
				if (element->config.direction == UiLayoutDir_LeftToRight) { layoutPos.x += child->layoutRec.width + child->config.padding.outer.right; }
				if (element->config.direction == UiLayoutDir_TopDown) { layoutPos.y += child->layoutRec.height + child->config.padding.outer.bottom; }
				if (element->config.direction == UiLayoutDir_RightToLeft) { layoutPos.x -= child->config.padding.outer.left; }
				if (element->config.direction == UiLayoutDir_BottomUp) { layoutPos.y -= child->config.padding.outer.top; }
				
				if (clipChildren) { child->clipRec = OverlapPartRec(element->clipRec, element->layoutRec); }
				else { child->clipRec = element->clipRec; }
			}
			else { child->clipRec = MakeRec(0, 0, UiCtx->screenSize.width, UiCtx->screenSize.height); }
			
			#if DEBUG_BUILD
			if (printDebug)
			{
				Str8 fullName = GetUiElementQualifiedName(UiCtx->frameArena, child);
				PrintLine_D("0x%016llX %.*s size=(%g,%g) layoutRec=(%g,%g,%g,%g)",
					child->id.id,
					StrPrint(fullName),
					child->layoutRec.width, child->layoutRec.height,
					child->layoutRec.x, child->layoutRec.y, child->layoutRec.x + child->layoutRec.width, child->layoutRec.y + child->layoutRec.height
				);
			}
			#endif
		}
	}
	
	VarArrayClear(&UiCtx->pendingScrollSets);
	UiCtx->layoutDone = true;
	UiCtx->hasDoneOneLayout = true;
	
	TrackMouseInteractionAfterUiLayout();
	TrackTouchInteractionAfterUiLayout();
	ScratchEnd(scratch);
}

// +==========================================+
// | UiRenderCmd_DepthAndHierarchySortCompare |
// +==========================================+
// i32 UiRenderCmd_DepthAndHierarchySortCompare(const void* left, const void* right, void* contextPntr)
static COMPARE_FUNC_DEF(UiRenderCmd_DepthAndHierarchySortCompare)
{
	DebugNotNull(left);
	DebugNotNull(right);
	UNUSED(contextPntr);
	UiRenderCmd* leftCmd = (UiRenderCmd*)left;
	UiRenderCmd* rightCmd = (UiRenderCmd*)right;
	if (leftCmd->depth < rightCmd->depth) { return 1; }
	else if (leftCmd->depth > rightCmd->depth) { return -1; }
	else
	{
		// return 0;
		if (leftCmd->srcElementIndex < rightCmd->srcElementIndex) { return -1; }
		else if (leftCmd->srcElementIndex > rightCmd->srcElementIndex) { return 1; }
		else
		{
			if (leftCmd->type == UiRenderCmdType_Text && rightCmd->type != UiRenderCmdType_Text) { return -1; }
			else if (leftCmd->type != UiRenderCmdType_Text && rightCmd->type == UiRenderCmdType_Text) { return 1; }
			else { return 0; }
		}
	}
}

PEXP UiRenderList* GetUiRenderList()
{
	DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr && UiCtx->frameStarted);
	
	// Close the root element if it's still open. This also acts as a way for us to know if GetUiRenderList has been called yet this frame
	if (UiCtx->currentElementIndex < UiCtx->elements.length)
	{
		DebugAssertMsg(UiCtx->currentElementIndex == 0, "Not all UI elements had a CloseUiElement call! UI hierarchy is potentially invalid!");
		CloseUiElement();
		UiSystemDoLayout();
	}
	
	// +==============================+
	// |          UI Render           |
	// +==============================+
	UiCtx->renderList.context = UiCtx;
	UiCtx->renderList.arena = UiCtx->frameArena;
	InitVarArrayWithInitial(UiRenderCmd, &UiCtx->renderList.commands, UiCtx->frameArena, UiCtx->elements.length); //Lower estimate (TODO: Should we decide on a better upper estimate?)
	VarArrayLoop(&UiCtx->elements, eIndex)
	{
		VarArrayLoopGet(UiElement, element, &UiCtx->elements, eIndex);
		if (DoesOverlapRec(element->layoutRec, element->clipRec, true))
		{
			Color32 colorRecursive = UiConfigColorToActualColor(element->config.colorRecursive);
			Color32 colorIfImage = (element->config.texture != nullptr || element->config.spriteSheet != nullptr) ? UiConfigColorToActualColor(element->config.color) : element->config.color;
			Color32 actualColor = ColorMultSimple(colorRecursive, colorIfImage);
			Color32 actualBorderColor = ColorMultSimple(element->config.borderColor, colorRecursive);
			Color32 actualTextColor = ColorMultSimple(element->config.textColor, colorRecursive);
			bool isBorderSameDepth = (AreSimilarR32(element->config.borderDepth, element->config.depth, DEFAULT_R32_TOLERANCE) || element->config.borderDepth == 0.0f);
			bool borderHasAlpha = (element->config.borderColor.a != 0 && (element->config.borderThickness.left != 0 || element->config.borderThickness.top != 0 || element->config.borderThickness.right != 0 || element->config.borderThickness.bottom != 0));
			if (actualColor.a != 0 || (borderHasAlpha && isBorderSameDepth))
			{
				UiRenderCmd* newCmd = VarArrayAdd(UiRenderCmd, &UiCtx->renderList.commands);
				DebugNotNull(newCmd);
				ClearPointer(newCmd);
				newCmd->type = UiRenderCmdType_Rectangle;
				newCmd->depth = element->config.depth;
				newCmd->srcElementIndex = element->elementIndex;
				newCmd->srcElementId = element->id;
				newCmd->clipRec = element->clipRec;
				newCmd->params = element->config.renderer;
				newCmd->color = actualColor;
				newCmd->rectangle.rectangle = element->layoutRec;
				newCmd->rectangle.cornerRadius = element->config.cornerRadius;
				if (element->config.spriteSheet != nullptr)
				{
					newCmd->rectangle.texture = &element->config.spriteSheet->texture;
					newCmd->rectangle.sourceRec = GetSheetCellRec(element->config.spriteSheet, element->config.sheetCell);
				}
				else if (element->config.texture != nullptr)
				{
					newCmd->rectangle.texture = element->config.texture;
					if (element->config.repeatingTexture)
					{
						newCmd->rectangle.sourceRec = MakeRecV(V2_Zero, ScaleV2(element->layoutRec.size, 1.0f / UiCtx->scale));
					}
					else if (element->config.textureSourceRec.x != 0 || element->config.textureSourceRec.y != 0 || element->config.textureSourceRec.width != 0 || element->config.textureSourceRec.height != 0)
					{
						newCmd->rectangle.sourceRec = element->config.textureSourceRec;
					}
					else 
					{
						newCmd->rectangle.sourceRec = MakeRecV(V2_Zero, ToV2Fromi(element->config.texture->size));
					}
				}
				
				if (isBorderSameDepth)
				{
					newCmd->rectangle.borderThickness = element->config.borderThickness;
					newCmd->rectangle.borderColor = actualBorderColor;
				}
			}
			if (!isBorderSameDepth && borderHasAlpha)
			{
				UiRenderCmd* newCmd = VarArrayAdd(UiRenderCmd, &UiCtx->renderList.commands);
				DebugNotNull(newCmd);
				ClearPointer(newCmd);
				newCmd->type = UiRenderCmdType_Rectangle;
				newCmd->depth = element->config.borderDepth;
				newCmd->srcElementIndex = element->elementIndex;
				newCmd->srcElementId = element->id;
				newCmd->clipRec = element->clipRec;
				newCmd->params = element->config.renderer;
				newCmd->color = Transparent;
				newCmd->rectangle.rectangle = element->layoutRec;
				newCmd->rectangle.borderThickness = element->config.borderThickness;
				newCmd->rectangle.borderColor = actualBorderColor;
				newCmd->rectangle.cornerRadius = element->config.cornerRadius;
			}
			
			r32 wrapWidth = element->config.textWrapWidth;
			if (element->config.sizing.x.type == UiSizingType_TextWrap)
			{
				wrapWidth = element->layoutRec.width+1;
				if (element->config.textWrapWidth != 0.0f && wrapWidth > element->config.textWrapWidth) { wrapWidth = element->config.textWrapWidth; }
			}
			
			if (!IsEmptyRichStr(element->config.richText))
			{
				rec textClipRec = element->clipRec;
				if (element->config.sizing.x.type == UiSizingType_TextClip) { textClipRec = OverlapPartRec(element->layoutRec, element->clipRec); }
				if (textClipRec.width > 0 && textClipRec.height > 0)
				{
					UiRenderCmd* newCmd = VarArrayAdd(UiRenderCmd, &UiCtx->renderList.commands);
					DebugNotNull(newCmd);
					ClearPointer(newCmd);
					newCmd->type = UiRenderCmdType_RichText;
					newCmd->depth = element->config.depth;
					newCmd->srcElementIndex = element->elementIndex;
					newCmd->srcElementId = element->id;
					newCmd->clipRec = textClipRec;
					newCmd->params = element->config.renderer;
					newCmd->color = actualTextColor;
					newCmd->text.alignment = element->config.alignment;
					newCmd->text.bounds = element->layoutRec;
					newCmd->richText.font = element->config.font;
					newCmd->richText.fontSize = (element->config.fontSize != 0.0f) ? element->config.fontSize : GetDefaultFontSize(newCmd->richText.font);
					newCmd->richText.fontStyle = element->config.fontStyle;
					newCmd->richText.wrapWidth = wrapWidth;
					newCmd->richText.position = AddV2(element->layoutRec.topLeft, MakeV2(0, GetFontMaxAscend(newCmd->richText.font, newCmd->richText.fontSize, newCmd->richText.fontStyle)));
					newCmd->richText.text = element->config.richText;
				}
			}
			else if (!IsEmptyStr(element->config.text))
			{
				rec textClipRec = element->clipRec;
				if (element->config.sizing.x.type == UiSizingType_TextClip) { textClipRec = OverlapPartRec(element->layoutRec, element->clipRec); }
				if (textClipRec.width > 0 && textClipRec.height > 0)
				{
					UiRenderCmd* newCmd = VarArrayAdd(UiRenderCmd, &UiCtx->renderList.commands);
					DebugNotNull(newCmd);
					ClearPointer(newCmd);
					newCmd->type = UiRenderCmdType_Text;
					newCmd->depth = element->config.depth;
					newCmd->srcElementIndex = element->elementIndex;
					newCmd->srcElementId = element->id;
					newCmd->clipRec = textClipRec;
					newCmd->params = element->config.renderer;
					newCmd->color = actualTextColor;
					newCmd->text.alignment = element->config.alignment;
					newCmd->text.bounds = element->layoutRec;
					newCmd->text.font = element->config.font;
					newCmd->text.fontSize = (element->config.fontSize != 0.0f) ? element->config.fontSize : GetDefaultFontSize(newCmd->text.font);
					newCmd->text.fontStyle = element->config.fontStyle;
					newCmd->richText.wrapWidth = wrapWidth;
					newCmd->text.position = AddV2(
						element->layoutRec.topLeft,
						MakeV2(
							element->config.padding.inner.left,
							element->config.padding.inner.top + GetFontMaxAscend(newCmd->text.font, newCmd->text.fontSize, newCmd->text.fontStyle))
					);
					newCmd->text.text = element->config.text;
				}
			}
		}
	}
	
	//NOTE: We used to sort but depth only, but we actually want to maintain ordering amongst same-depth elements so we sort by cmd->elementIndex secondarily
	QuickSortVarArray(UiRenderCmd, &UiCtx->renderList.commands, UiRenderCmd_DepthAndHierarchySortCompare, nullptr);
	
	return &UiCtx->renderList;
}

PEXP void EndUiFrame()
{
	DebugAssert(UiCtx != nullptr && UiCtx->arena != nullptr && UiCtx->frameStarted);
	
	ClearStruct(UiCtx->renderList); //Memset to zero since it was allocated from frameArena and will get freed in the ResetToMark below
	
	FlagUnset(UiCtx->frameArena->flags, ArenaFlag_DontPop);
	ArenaResetToMark(UiCtx->frameArena, UiCtx->frameArenaMark);
	UiCtx->frameArena = nullptr;
	
	UiCtx->keyboard = nullptr;
	UiCtx->mouse = nullptr;
	UiCtx->touchscreen = nullptr;
	
	UiCtx->frameStarted = false;
	UiCtx = nullptr;
}

#endif //PIG_CORE_IMPLEMENTATION

#endif //BUILD_WITH_PIG_UI

#endif //  _UI_SYSTEM_H
 