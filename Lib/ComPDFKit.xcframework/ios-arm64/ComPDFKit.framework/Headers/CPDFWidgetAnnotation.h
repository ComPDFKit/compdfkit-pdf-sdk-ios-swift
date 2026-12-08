//
//  CPDFWidgetAnnotation.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import <ComPDFKit/CPDFAnnotation.h>

@class CPDFFont;
@class CPDFAction;

/**
 * Visibility of a form field, as shown in the form field properties of PDF editors.
 *
 * @discussion Maps to the annotation flags (/F) Hidden, Print and NoView of the widget.
 *             Setting a visibility clears Hidden, Print and NoView and then writes the combination below;
 *             all other annotation flags are kept.
 */
typedef NS_ENUM(NSInteger, CPDFWidgetVisibility) {
    /** Visible on screen and printed (Print). */
    CPDFWidgetVisibilityVisible = 0,
    /** Neither displayed nor printed (Hidden). */
    CPDFWidgetVisibilityHidden,
    /** Visible on screen but not printed (no flag). */
    CPDFWidgetVisibilityVisibleNoPrint,
    /** Not displayed on screen but printed (NoView + Print). */
    CPDFWidgetVisibilityHiddenPrintable
};

/**
 * Events (triggers) that can run an action on a form field.
 *
 * @discussion All triggers are stored in the widget's additional-actions dictionary (/AA): U, D, E, X, Fo, Bl
 *             for the mouse and focus events, K, F, V, C for the field events Keystroke, Format, Validate and
 *             Calculate (normally JavaScript). CPDFWidgetActionTriggerMouseUp is /AA /U; it is not the activation
 *             action (/A) of a push button, which is CPDFButtonWidgetAnnotation.action.
 */
typedef NS_ENUM(NSInteger, CPDFWidgetActionTrigger) {
    /** The mouse button is released inside the field (/AA /U). */
    CPDFWidgetActionTriggerMouseUp = 0,
    /** The mouse button is pressed inside the field (/AA /D). */
    CPDFWidgetActionTriggerMouseDown,
    /** The pointer enters the field (/AA /E). */
    CPDFWidgetActionTriggerMouseEnter,
    /** The pointer leaves the field (/AA /X). */
    CPDFWidgetActionTriggerMouseExit,
    /** The field receives the input focus (/AA /Fo). */
    CPDFWidgetActionTriggerOnFocus,
    /** The field loses the input focus (/AA /Bl). */
    CPDFWidgetActionTriggerOnBlur,
    /** The user types into or changes the field (/AA /K). */
    CPDFWidgetActionTriggerKeystroke,
    /** The field value is formatted for display (/AA /F). */
    CPDFWidgetActionTriggerFormat,
    /** The field value is about to change and can be checked (/AA /V). */
    CPDFWidgetActionTriggerValidate,
    /** The field value is recalculated after another field changes (/AA /C). */
    CPDFWidgetActionTriggerCalculate
};

/**
 * Color spaces of a form field color, given by the number of components of the PDF color array.
 */
typedef NS_ENUM(NSInteger, CPDFColorComponentsSpace) {
    /** One component: gray level, 0 (black) to 1 (white). */
    CPDFColorComponentsSpaceGray = 1,
    /** Three components: red, green, blue. */
    CPDFColorComponentsSpaceRGB = 3,
    /** Four components: cyan, magenta, yellow, black. */
    CPDFColorComponentsSpaceCMYK = 4
};

/**
 * An immutable form field color in the device color space it is stored in (DeviceGray, DeviceRGB or DeviceCMYK).
 *
 * @discussion Used by CPDFWidgetAnnotation.backgroundColorComponents, borderColorComponents and
 *             fontColorComponents, which keep the color space as written in the PDF instead of converting to RGB.
 *             Components are clamped to 0..1.
 */
@interface CPDFColorComponents : NSObject <NSCopying>

/** Creates a DeviceGray color; gray is 0 (black) to 1 (white), values outside that range are clamped. */
+ (instancetype)grayColorWithWhite:(CGFloat)gray;
/** Creates a DeviceRGB color; each component is 0 to 1, values outside that range are clamped. */
+ (instancetype)rgbColorWithRed:(CGFloat)red green:(CGFloat)green blue:(CGFloat)blue;
/** Creates a DeviceCMYK color; each component is 0 to 1, values outside that range are clamped. */
+ (instancetype)cmykColorWithCyan:(CGFloat)cyan magenta:(CGFloat)magenta yellow:(CGFloat)yellow black:(CGFloat)black;

/**
 * The color space of the color.
 */
@property (nonatomic,readonly) CPDFColorComponentsSpace space;

/**
 * The components of the color (1, 3 or 4 values, see space), each between 0 and 1.
 */
@property (nonatomic,readonly) NSArray<NSNumber *> *components;

@end

/**
 * Line style of the form field border. The values match the PDF /BS /S entries (S, D, B, I, U).
 */
typedef NS_ENUM(NSInteger, CPDFWidgetBorderStyle) {
    CPDFWidgetBorderStyleSolid = 0,
    CPDFWidgetBorderStyleDashed,
    CPDFWidgetBorderStyleBeveled,
    CPDFWidgetBorderStyleInset,
    CPDFWidgetBorderStyleUnderline
};

/**
 * Kind of value formatting attached to a form field (Acrobat: Properties > Format).
 */
typedef NS_ENUM(NSInteger, CPDFWidgetFormatType) {
    CPDFWidgetFormatTypeNone = 0,
    CPDFWidgetFormatTypeNumber,
    CPDFWidgetFormatTypePercent,
    CPDFWidgetFormatTypeDate,
    CPDFWidgetFormatTypeTime,
    CPDFWidgetFormatTypeSpecial,
    CPDFWidgetFormatTypeMask,
    CPDFWidgetFormatTypeCustom
};

/**
 * Special formats offered by Acrobat. The values match Acrobat's AFSpecial_Format(0...3)
 * (verified against Acrobat). Arbitrary masks use -setMaskFormat: instead.
 */
typedef NS_ENUM(NSInteger, CPDFWidgetSpecialFormat) {
    CPDFWidgetSpecialFormatZipCode = 0,
    CPDFWidgetSpecialFormatZipCodePlus4,
    CPDFWidgetSpecialFormatPhoneNumber,
    CPDFWidgetSpecialFormatSocialSecurityNumber
};

/**
 * Kind of validation attached to a form field (Acrobat: Properties > Validate).
 */
typedef NS_ENUM(NSInteger, CPDFWidgetValidateType) {
    CPDFWidgetValidateTypeNone = 0,
    /// Value must lie in a numeric range; see validateMinimum / validateMaximum.
    CPDFWidgetValidateTypeRange,
    /// A JavaScript validation script is attached; see validateScript.
    CPDFWidgetValidateTypeCustom,
    /// A validation entry exists but the core could not parse it.
    CPDFWidgetValidateTypeInvalid
};

/**
 * Kind of calculation attached to a form field (Acrobat: Properties > Calculate).
 */
typedef NS_ENUM(NSInteger, CPDFWidgetCalculateType) {
    CPDFWidgetCalculateTypeNone = 0,
    CPDFWidgetCalculateTypeSum,
    CPDFWidgetCalculateTypeProduct,
    CPDFWidgetCalculateTypeAverage,
    CPDFWidgetCalculateTypeMinimum,
    CPDFWidgetCalculateTypeMaximum,
    /// Simplified field notation script, see calculateScript.
    CPDFWidgetCalculateTypeSimpleField,
    /// Custom JavaScript calculation script, see calculateScript.
    CPDFWidgetCalculateTypeCustom
};

/**
 * A read-only snapshot of the format attached to a form field. Only the properties that belong
 * to `type` carry meaning; the others keep their defaults.
 */
@interface CPDFWidgetFormat : NSObject

@property (nonatomic, readonly) CPDFWidgetFormatType type;

/// Number / Percent: decimal places (0-10).
@property (nonatomic, readonly) NSInteger decimalPlaces;
/// Number / Percent: separator style (0-4).
@property (nonatomic, readonly) NSInteger separatorStyle;
/// Number: negative number style (0 normal, 1 red text, 2 parentheses).
@property (nonatomic, readonly) NSInteger negativeStyle;
/// Number: currency symbol, empty when none.
@property (nonatomic, readonly, copy) NSString *currencySymbol;
/// Number: YES when the currency symbol is placed before the number.
@property (nonatomic, readonly) BOOL currencySymbolIsPrefix;
/// Date: Acrobat date pattern such as "mm/dd/yy".
@property (nonatomic, readonly, copy) NSString *dateFormat;
/// Time: Acrobat time pattern such as "HH:MM".
@property (nonatomic, readonly, copy) NSString *timeFormat;
/// Special: see CPDFWidgetSpecialFormat.
@property (nonatomic, readonly) NSInteger specialFormat;
/// Mask: arbitrary mask pattern.
@property (nonatomic, readonly, copy) NSString *mask;
/// The JavaScript that backs the format (/AA /F), empty when none.
@property (nonatomic, readonly, copy) NSString *script;

@end

/**
 * A CPDFWidgetAnnotation object is a collection of fields for gathering information interactively from the user.
 */
@interface CPDFWidgetAnnotation : CPDFAnnotation

/**
 * Method to get / set the border color used for the form field.
 */
@property (nonatomic,strong) CPDFKitPlatformColor *borderColor;

/**
 * Method to ge t/ set the background color used for the form field.
 */
@property (nonatomic,strong) CPDFKitPlatformColor *backgroundColor;

/**
 * remove backgroundColor(Set it to transparent, or set SetBackgroundColor: to nil)
 */

- (BOOL)removeBackgroundColor;

@property (nonatomic,assign) CGFloat backgroundOpacity;

/**
 * Method to set the font name used for the annotation’s form field.
 */
@property (nonatomic,strong) CPDFFont *cFont;

/**
 * Method to get the font size used for the annotation’s form field.
 */
@property (nonatomic,assign) CGFloat fontSize;

/**
 * Method to get / set the font used for the form field.
 */
@property (nonatomic,strong) CPDFKitPlatformFont *font DEPRECATED_MSG_ATTRIBUTE("use setCFont:fontSize:");


/**
 * Method to get / set the font color used for the form field.
 */
@property (nonatomic,strong) CPDFKitPlatformColor *fontColor;

/**
 * Returns the type of the form. Examples include: "ComboBox", "TextField", etc.
 */
@property (nonatomic,readonly) NSString *widgetType;

/**
 * Internal name for the field.
 */
- (NSString *)fieldName;
- (void)setFieldName:(NSString *)name;

/**
 * Method to get / set whether the form field is required (the Required bit of the field's /Ff entry).
 *
 * @discussion The flag belongs to the form field, so it is inherited from a parent field when the widget itself has no /Ff entry.
 */
- (BOOL)requiredFlag;
- (void)setRequiredFlag:(BOOL)requiredFlag;

- (void)reset;

#pragma mark - Field Properties

/**
 * Method to get / set the visibility of the form field.
 *
 * @discussion -setHidden: on a widget writes through this property: YES sets CPDFWidgetVisibilityHidden,
 *             NO sets CPDFWidgetVisibilityVisible. -isHidden returns YES when the visibility is
 *             CPDFWidgetVisibilityHidden or CPDFWidgetVisibilityHiddenPrintable.
 *
 * @see CPDFWidgetVisibility
 */
@property (nonatomic,assign) CPDFWidgetVisibility visibility;

/**
 * Method to get / set the text alignment (quadding, /Q) of the form field.
 *
 * @discussion Supported: NSTextAlignmentLeft, NSTextAlignmentCenter and NSTextAlignmentRight. Other values are ignored.
 *             Applies to all form field types; for text fields this is the same value as CPDFTextWidgetAnnotation.alignment.
 */
@property (nonatomic,assign) NSTextAlignment textAlignment;

/**
 * Method to get / set the rotation of the form field content, in degrees counterclockwise.
 *
 * @discussion Valid values are 0, 90, 180 and 270; other values are ignored. The value is stored in the
 *             appearance characteristics dictionary (/MK /R); 0 removes the entry.
 *             This is the field's own rotation, as shown in the form field properties of PDF editors. It is
 *             independent of the page rotation and of the appearance-stream rotation used for no-rotate annotations.
 */
@property (nonatomic,assign) NSInteger fieldRotation;

/**
 * Method to get / set whether the form field must have a value when the form is submitted (field flag Required).
 */
@property (nonatomic,assign) BOOL isRequired;

/**
 * Returns the action run by the form field for the given trigger, or nil if there is none.
 *
 * @discussion The returned object is a CPDFGoToAction, CPDFURLAction, CPDFNamedAction or CPDFResetFormAction for
 *             those action types; other action types (for example JavaScript) are returned as CPDFAction, use its type.
 *
 * @see CPDFWidgetActionTrigger
 */
- (CPDFAction *)actionForTrigger:(CPDFWidgetActionTrigger)trigger;

/**
 * Sets the action run by the form field for the given trigger. Passing nil removes the action.
 *
 * @return YES if the action was written.
 *
 * @see CPDFWidgetActionTrigger
 */
- (BOOL)setAction:(CPDFAction *)action forTrigger:(CPDFWidgetActionTrigger)trigger;

/**
 * Removes the action run by the form field for the given trigger.
 *
 * @return YES if the field no longer has an action for the trigger.
 */
- (BOOL)removeActionForTrigger:(CPDFWidgetActionTrigger)trigger;

/**
 * Method to get / set the mapping name of the form field (/TM), used when exporting the form data.
 *
 * @discussion Setting nil or an empty string writes an empty mapping name.
 */
@property (nonatomic,strong) NSString *mappingName;

/**
 * Method to get / set whether the form field is excluded when the form is submitted or exported (field flag NoExport).
 */
@property (nonatomic,assign) BOOL noExport;

/**
 * Method to get / set the tab order position of the form field on its page, or -1 if it cannot be determined.
 *
 * @discussion The value is the one-based position of the widget among the widget annotations of its page, in the
 *             order of the page's annotation array (/Annots); the first widget is 1. Setting it moves the widget in
 *             that array; other annotations keep their relative order. Values less than 1 are ignored.
 *             Viewers follow this order when the page has no /Tabs entry or uses structure order (/Tabs /S);
 *             pages with row or column order (/Tabs /R, /C) are navigated by position instead.
 */
@property (nonatomic,assign) NSInteger tabIndex;

/**
 * Method to get / set the background color of the form field (/MK /BG) in its stored color space.
 *
 * @discussion Returns nil when the field has no background color. Setting a gray or CMYK color writes a 1- or 4-component
 *             array; setting nil removes the background color. backgroundColor keeps reading and writing RGB only;
 *             after a gray or CMYK color is set, backgroundColor returns an approximate RGB conversion.
 */
@property (nonatomic,copy) CPDFColorComponents *backgroundColorComponents;

/**
 * Method to get / set the border color of the form field (/MK /BC) in its stored color space.
 *
 * @discussion Same rules as backgroundColorComponents; borderColor keeps reading and writing RGB only.
 */
@property (nonatomic,copy) CPDFColorComponents *borderColorComponents;

/**
 * Method to get / set the text color of the form field (the color operator g, rg or k of /DA) in its stored color space.
 *
 * @discussion Setting is supported on text fields, push buttons, combo boxes and list boxes; on other field types it is
 *             ignored. nil is ignored. fontColor keeps reading and writing RGB only; after a gray or CMYK color is set,
 *             fontColor returns an approximate RGB conversion.
 */
@property (nonatomic,copy) CPDFColorComponents *fontColorComponents;

#pragma mark - Border style

/**
 * Line style of the field border. Setting it rebuilds the appearance stream.
 */
@property (nonatomic, assign) CPDFWidgetBorderStyle widgetBorderStyle;

#pragma mark - Field name

/**
 * Returns YES when a field with the given fully qualified name already exists in the document.
 *
 * @discussion The receiver's own name counts (it returns YES), so compare against the current
 * name before asking when renaming. -setFieldName: does not reject a taken name. In Acrobat, giving
 * two fields the same name makes them one field that shares a value.
 */
- (BOOL)existsFieldName:(NSString *)name;

#pragma mark - Format

/**
 * Returns the format attached to the field, or nil when the field has none.
 */
- (nullable CPDFWidgetFormat *)format;

/**
 * Attaches a number format.
 *
 * @param decimalPlaces   Decimal places, 0-10.
 * @param separatorStyle  Thousands / decimal separator style, 0-4.
 * @param negativeStyle   0 normal, 1 red text, 2 parentheses.
 * @param currencySymbol  Currency symbol, may be nil or empty. A symbol containing a double quote,
 *                        backslash or line break returns NO.
 * @param prefix          YES to place the symbol before the number.
 */
- (BOOL)setNumberFormatWithDecimalPlaces:(NSInteger)decimalPlaces
                          separatorStyle:(NSInteger)separatorStyle
                           negativeStyle:(NSInteger)negativeStyle
                          currencySymbol:(nullable NSString *)currencySymbol
                    currencySymbolPrefix:(BOOL)prefix;

/** Attaches a percent format (decimal places 0-10, separator style 0-4). */
- (BOOL)setPercentFormatWithDecimalPlaces:(NSInteger)decimalPlaces separatorStyle:(NSInteger)separatorStyle;

/** Attaches one of the special formats. */
- (BOOL)setSpecialFormat:(CPDFWidgetSpecialFormat)specialFormat;

/** Attaches an arbitrary mask format, e.g. "AAA-999". Pass the bare mask; it is quoted internally. */
- (BOOL)setMaskFormat:(NSString *)mask;

/**
 * Attaches a custom format script.
 *
 * @discussion The script is stored in the PDF; it is not executed by this call.
 */
- (BOOL)setCustomFormatScript:(NSString *)script;

/** Removes any attached format. */
- (BOOL)removeFormat;

#pragma mark - Validation

/** The kind of validation attached to the field. */
@property (nonatomic, readonly) CPDFWidgetValidateType validateType;

/** Lower bound of a range validation, nil when there is none. */
@property (nonatomic, readonly, nullable) NSNumber *validateMinimum;

/** Upper bound of a range validation, nil when there is none. */
@property (nonatomic, readonly, nullable) NSNumber *validateMaximum;

/** The custom validation script, nil when the validation is not a custom one. */
@property (nonatomic, readonly, nullable) NSString *validateScript;

/**
 * Attaches a range validation. Pass nil for a bound that should not apply. Returns NO when both
 * bounds are nil.
 */
- (BOOL)setValidateMinimum:(nullable NSNumber *)minimum maximum:(nullable NSNumber *)maximum;

/**
 * Attaches a custom validation script.
 *
 * @discussion The script is stored in the PDF; it is not executed by this call.
 */
- (BOOL)setValidateScript:(NSString *)script;

/** Removes any attached validation. */
- (BOOL)removeValidate;

#pragma mark - Calculation

/** The kind of calculation attached to the field. */
@property (nonatomic, readonly) CPDFWidgetCalculateType calculateType;

/** Names of the fields taking part in a Sum / Product / Average / Minimum / Maximum calculation. */
@property (nonatomic, readonly) NSArray<NSString *> *calculateFieldNames;

/** The script of a SimpleField / Custom calculation, nil otherwise. SimpleField can be read but not written: the core declares its setter without shipping an implementation. */
@property (nonatomic, readonly, nullable) NSString *calculateScript;

/**
 * Attaches a Sum / Product / Average / Minimum / Maximum calculation over the named fields.
 * Returns NO for any other type, an empty field list, or a field name containing a
 * double quote, backslash, comma or line break.
 */
- (BOOL)setCalculateType:(CPDFWidgetCalculateType)type fieldNames:(NSArray<NSString *> *)fieldNames;

/**
 * Attaches a custom JavaScript calculation, e.g. `doc.getFieldValue(`Text1`) + doc.getFieldValue(`Text2`) * 2 - 200;`.
 *
 * @discussion The script is stored in the PDF; this call does not run it and does not refresh
 * dependent fields.
 */
- (BOOL)setCustomCalculateScript:(NSString *)script;

/** Removes any attached calculation. */
- (BOOL)removeCalculate;

@end

NS_ASSUME_NONNULL_BEGIN

/**
 * Tool tip, tab order and AcroForm field tree management of form widgets.
 *
 * @discussion Structure edits (tool tip, AcroForm field tree, appearance rebuild) require the form license and, on
 *             success, mark the document as modified.
 */
@interface CPDFWidgetAnnotation (Form)

/**
 * The tool tip (/TU) of the form field; empty if none.
 */
- (NSString *)toolTips;

/**
 * Sets the tool tip (/TU) of the form field. nil clears it.
 */
- (void)setToolTips:(nullable NSString *)toolTips;

/**
 * Links the widget into the AcroForm /Fields tree. Returns YES on success.
 *
 * @discussion Widgets created with -initWithPage:... are linked automatically; use this to link back a widget
 *             that was removed with -removeFromAcroFormFields.
 */
- (BOOL)addToAcroFormFields;

/**
 * Removes the widget from the AcroForm /Fields tree (or its parent /Kids) and prunes empty ancestors.
 * It does not remove the widget from the page; calling it again also returns YES.
 */
- (BOOL)removeFromAcroFormFields;

/**
 * Rebuilds the appearance stream with an explicit font file, for fields whose text needs a font the
 * document does not embed (typically CJK).
 *
 * @param fontPath Path of the font file; nil or empty selects the system default. A path that
 *                 cannot be read returns NO and leaves the appearance untouched.
 * @param fontName Name of the font; nil or empty selects the system default.
 */
- (BOOL)updateAppearanceStreamWithFontPath:(nullable NSString *)fontPath fontName:(nullable NSString *)fontName;

@end

NS_ASSUME_NONNULL_END
