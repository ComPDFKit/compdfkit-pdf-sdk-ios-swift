//
//  CPDFButtonWidgetAnnotation.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import <ComPDFKit/CPDFWidgetAnnotation.h>

typedef NS_ENUM(NSInteger, CPDFWidgetControlType) {
    CPDFWidgetUnknownControl = -1,
    CPDFWidgetPushButtonControl = 0,
    CPDFWidgetRadioButtonControl = 1,
    CPDFWidgetCheckBoxControl = 2
};

typedef NS_ENUM(NSInteger, CPDFWidgetButtonStyle) {
    CPDFWidgetButtonStyleNone = -1,
    CPDFWidgetButtonStyleCheck = 0,
    CPDFWidgetButtonStyleCircle,
    CPDFWidgetButtonStyleCross,
    CPDFWidgetButtonStyleDiamond,
    CPDFWidgetButtonStyleSquare,
    CPDFWidgetButtonStyleStar
};

/**
 * Appearance states of a push button that can have their own caption.
 */
typedef NS_ENUM(NSInteger, CPDFButtonCaptionState) {
    /** Normal caption (/MK /CA). */
    CPDFButtonCaptionStateNormal = 0,
    /** Rollover caption (/MK /RC), shown while the pointer is over the button. */
    CPDFButtonCaptionStateRollover,
    /** Down caption (/MK /AC), shown while the button is pressed. */
    CPDFButtonCaptionStateDown
};

/**
 * Visual effect of a push button when it is clicked (/H).
 */
typedef NS_ENUM(NSInteger, CPDFButtonHighlightMode) {
    /** No highlighting (/N). */
    CPDFButtonHighlightModeNone = 0,
    /** Inverts the colors of the button area (/I). */
    CPDFButtonHighlightModeInvert,
    /** Inverts the border of the button (/O). */
    CPDFButtonHighlightModeOutline,
    /** Shows the down appearance, so the button looks pushed below the page (/P). */
    CPDFButtonHighlightModePush
};

/**
 * Position of the caption relative to the icon of a push button (/MK /TP).
 */
typedef NS_ENUM(NSInteger, CPDFButtonLayout) {
    /** Caption only, no icon (/TP 0). */
    CPDFButtonLayoutLabelOnly = 0,
    /** Icon only, no caption (/TP 1). */
    CPDFButtonLayoutIconOnly,
    /** Caption below the icon (/TP 2). */
    CPDFButtonLayoutIconTopLabelBottom,
    /** Caption above the icon (/TP 3). */
    CPDFButtonLayoutLabelTopIconBottom,
    /** Caption to the right of the icon (/TP 4). */
    CPDFButtonLayoutIconLeftLabelRight,
    /** Caption to the left of the icon (/TP 5). */
    CPDFButtonLayoutLabelLeftIconRight,
    /** Caption drawn over the icon (/TP 6). */
    CPDFButtonLayoutLabelOverIcon
};

/**
 * When the icon of a push button is scaled to fit the button (/MK /IF /SW).
 */
typedef NS_ENUM(NSInteger, CPDFButtonIconScaleWhen) {
    /** Always scale the icon (/SW /A). */
    CPDFButtonIconScaleWhenAlways = 0,
    /** Scale only when the icon is bigger than the button (/SW /B). */
    CPDFButtonIconScaleWhenBigger,
    /** Scale only when the icon is smaller than the button (/SW /S). */
    CPDFButtonIconScaleWhenSmaller,
    /** Never scale the icon (/SW /N). */
    CPDFButtonIconScaleWhenNever
};

/**
 * How the icon of a push button is scaled (/MK /IF /S).
 */
typedef NS_ENUM(NSInteger, CPDFButtonIconScaleType) {
    /** Fill the button, ignoring the aspect ratio (/S /A). */
    CPDFButtonIconScaleTypeAnamorphic = 0,
    /** Keep the aspect ratio (/S /P). */
    CPDFButtonIconScaleTypeProportional
};

/**
 * Icon fit of a push button (/MK /IF): how the icon is scaled and placed inside the button.
 */
@interface CPDFButtonIconFit : NSObject <NSCopying>

/**
 * When the icon is scaled. Default CPDFButtonIconScaleWhenAlways.
 */
@property (nonatomic,assign) CPDFButtonIconScaleWhen scaleWhen;

/**
 * How the icon is scaled. Default CPDFButtonIconScaleTypeProportional.
 */
@property (nonatomic,assign) CPDFButtonIconScaleType scaleType;

/**
 * Horizontal position of the icon in the leftover space, 0 (left) to 1 (right) (/A). Default 0.5.
 */
@property (nonatomic,assign) CGFloat horizontalAlignment;

/**
 * Vertical position of the icon in the leftover space, 0 (bottom) to 1 (top) (/A). Default 0.5.
 */
@property (nonatomic,assign) CGFloat verticalAlignment;

/**
 * Whether the icon is scaled to the full button bounds, ignoring the border width (/FB). Default NO.
 */
@property (nonatomic,assign) BOOL fitBounds;

@end

@class CPDFAction;

/**
 * A CPDFButtonWidgetAnnotation object provides user interactivity on a page of a PDF document. There are three types of buttons available: push button, radio button, and checkbox.
 *
 * @discussion CPDFButtonWidgetAnnotation inherits general annotation behavior from the CPDFWidgetAnnotation class.
 *
 * @note Migration from previous versions:
 *       Use @c -initWithPage:document:controlType: to create button widget annotations,
 *       then call @c -[CPDFPage updateAndAddAnnotation:] to attach them.
 */
@interface CPDFButtonWidgetAnnotation : CPDFWidgetAnnotation

/**
 * Initializes a button widget annotation with page, document and control type.
 *
 * @param page        The page on which the annotation will reside.
 * @param document    The document that owns the page.
 * @param controlType The button type (checkbox, radio button, push button).
 *
 * @discussion Creates the engine object and binds it to the page.
 *             Call @c -[CPDFPage updateAndAddAnnotation:] to finish registration.
 */
- (nullable instancetype)initWithPage:(CPDFPage *)page document:(CPDFDocument *)document controlType:(CPDFWidgetControlType)controlType;

/**
 * Returns the type of the control.
 *
 * @see CPDFWidgetControlType
 */
- (CPDFWidgetControlType)controlType;

/**
 * Returns the state of the control.
 *
 * @discussion Applies to CPDFWidgetRadioButtonControl or CPDFWidgetCheckBoxControl only.
 */
- (NSInteger)state;
/**
 * Sets the state of the control.
 *
 * @discussion Applies to CPDFWidgetRadioButtonControl or CPDFWidgetCheckBoxControl only.
 */
- (void)setState:(NSInteger)value;

/**
 * Returns the text of the label on a push button control.
 *
 * @discussion This method applies only to the label drawn on a control of type CPDFWidgetPushButtonControl.
 */
- (NSString *)caption;
/**
 * Sets the text of the label on a push button control.
 *
 * @discussion This method applies only to the label drawn on a control of type CPDFWidgetPushButtonControl.
 */
- (void)setCaption:(NSString *)name;

/**
 * Returns the caption of a push button for the given appearance state, or nil.
 *
 * @discussion Applies to CPDFWidgetPushButtonControl only; other control types return nil.
 *             CPDFButtonCaptionStateNormal is the same value as -caption.
 */
- (nullable NSString *)captionForState:(CPDFButtonCaptionState)state;

/**
 * Sets the caption of a push button for the given appearance state.
 *
 * @discussion Applies to CPDFWidgetPushButtonControl only; other control types return NO and nothing is changed.
 *
 * @return YES if the caption was written.
 */
- (BOOL)setCaption:(NSString *)caption forState:(CPDFButtonCaptionState)state;

/**
 * Method to get / set the highlight mode of a push button.
 *
 * @discussion Applies to CPDFWidgetPushButtonControl only; other control types return CPDFButtonHighlightModeNone
 *             and setting is ignored.
 */
@property (nonatomic, assign) CPDFButtonHighlightMode highlightMode;

/**
 * Method to get / set whether a check box is checked by default (its default value /DV), used when the form is reset.
 *
 * @discussion Applies to CPDFWidgetCheckBoxControl only; other control types return NO and setting is ignored.
 *             Setting the default does not change the current state.
 */
@property (nonatomic, assign) BOOL isDefaultChecked;

/**
 * Method to get / set whether a radio button is the default selection of its group (the group's default value /DV),
 * used when the form is reset.
 *
 * @discussion Applies to CPDFWidgetRadioButtonControl only; other control types return NO and setting is ignored.
 *             Setting the default does not change the current state.
 */
@property (nonatomic, assign) BOOL isDefaultSelected;

/**
 * The activation (mouse-up) action of a push button.
 *
 * @discussion Applies to CPDFWidgetPushButtonControl only. For other triggers and control types,
 *             use -[CPDFWidgetAnnotation actionForTrigger:] and -[CPDFWidgetAnnotation setAction:forTrigger:].
 */
@property (nonatomic, strong) CPDFAction *action;

- (BOOL)isTick;
- (void)setIsTick:(NSInteger)isTick;

/**
 *Get the button selected style of check boxes or radio buttons.
 *
 * @see CPDFWidgetButtonStyle
 */
- (CPDFWidgetButtonStyle)widgetCheckStyle;

/**
 * Set the button selected style of check boxes or radio buttons.
 *
 * @see CPDFWidgetButtonStyle
 */
- (void)setWidgetCheckStyle:(CPDFWidgetButtonStyle)widgetCheckStyle;

/**
 * Method to get / set whether a radio button group always has exactly one button selected, so that clicking the selected
 * button does not deselect it (field flag NoToggleToOff).
 *
 * @discussion Applies to CPDFWidgetRadioButtonControl only; other control types return NO and setting is ignored.
 */
@property (nonatomic, assign) BOOL noToggleToOff;

#pragma mark - Push Button Icon

/**
 * Sets the icon of a push button for the given appearance state from an image file (JPEG or PNG).
 *
 * @param path     Path of the image file.
 * @param maskPath Optional path of a grayscale image used as soft mask (transparency) of the icon, or nil.
 * @param state    CPDFButtonCaptionStateNormal (/MK /I), CPDFButtonCaptionStateRollover (/MK /RI) or
 *                 CPDFButtonCaptionStateDown (/MK /IX).
 *
 * @discussion Applies to CPDFWidgetPushButtonControl only. The icon is drawn according to layout and iconFit; set layout
 *             to CPDFButtonLayoutIconOnly (or a layout with a label) to show it. An image field, as created by PDF
 *             editors, is a push button with an icon and layout CPDFButtonLayoutIconOnly.
 *
 * @return YES if the icon was written.
 */
- (BOOL)setIconImageAtPath:(NSString *)path maskPath:(NSString *)maskPath forState:(CPDFButtonCaptionState)state;

/**
 * Same as -setIconImageAtPath:maskPath:forState: without a mask.
 */
- (BOOL)setIconImageAtPath:(NSString *)path forState:(CPDFButtonCaptionState)state;

/**
 * Sets the icon of a push button for the given appearance state from an image.
 *
 * @discussion The image is written to a temporary PNG file, which is removed afterwards.
 *             See -setIconImageAtPath:maskPath:forState:.
 */
- (BOOL)setIconImage:(CPDFKitPlatformImage *)image forState:(CPDFButtonCaptionState)state;

/**
 * Removes the icon of a push button for the given appearance state.
 *
 * @return YES if the button no longer has an icon for the state.
 */
- (BOOL)clearIconForState:(CPDFButtonCaptionState)state;

/**
 * Returns whether a push button has an icon for the given appearance state.
 */
- (BOOL)hasIconForState:(CPDFButtonCaptionState)state;

/**
 * Method to get / set the icon fit of a push button.
 *
 * @discussion Applies to CPDFWidgetPushButtonControl only; other control types return nil and setting is ignored.
 *             nil is ignored.
 */
@property (nonatomic, copy) CPDFButtonIconFit *iconFit;

/**
 * Method to get / set the position of the caption relative to the icon of a push button.
 *
 * @discussion Applies to CPDFWidgetPushButtonControl only; other control types return CPDFButtonLayoutLabelOnly and
 *             setting is ignored.
 */
@property (nonatomic, assign) CPDFButtonLayout layout;


@end

NS_ASSUME_NONNULL_BEGIN

/**
 * Group and default-state API of radio buttons and check boxes.
 *
 * @discussion Structure edits (group name, default state) require the form license; -setGroupChecked: changes the
 *             field value and requires the form-fill license.
 */
@interface CPDFButtonWidgetAnnotation (Group)

/**
 * Returns the group name of the button widget (radio button or check box; empty for other controls).
 */
- (NSString *)groupName;

/**
 * Sets the group name of the button widget.
 *
 * @discussion Requires the form license. Returns NO for controls other than radio buttons and check boxes.
 *             For check boxes the group name is the field name, so this renames the field; an empty or nil
 *             name returns NO, and YES is returned only when the field name was actually changed.
 */
- (BOOL)setGroupName:(nullable NSString *)groupName;

/**
 * Whether the radio button is selected by default (the state a form reset returns to). Radio buttons only.
 */
- (BOOL)defaultSelected;

/**
 * Sets whether the radio button is selected by default. Radio buttons only; requires the form license.
 */
- (BOOL)setDefaultSelected:(BOOL)defaultSelected;

/**
 * Checks or unchecks the radio button as a whole group. Radio buttons only; requires the form-fill license.
 *
 * @discussion When checking, the other members of the group are turned off and the field value names this
 *             member. Returns YES only if this widget changed and every other member ended up in the expected state.
 */
- (BOOL)setGroupChecked:(BOOL)checked;

@end

NS_ASSUME_NONNULL_END
