//
//  CPDFFreeTextAnnotation.h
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

/**
 * A CPDFFreeTextAnnotation object displays text on a page.
 *
 * @discussion The CPDFAnnotation class’s contents and setContents: methods let you get and set the textual content for a CPDFFreeTextAnnotation object.
 */
@interface CPDFFreeTextAnnotation : CPDFAnnotation

/**
 * Method to get the font used for the annotation’s text field.
 * Set freetext after manually updateAppearanceStream
 */
@property (nonatomic,strong) CPDFKitPlatformFont *font DEPRECATED_MSG_ATTRIBUTE("use setCFont: and setFontSize:");

/**
 * Method to set the font name used for the annotation’s text field.
 * Set freetext after manually updateAppearanceStream
 */
@property (nonatomic,strong) CPDFFont *cFont;

/**
 * Method to get the font size used for the annotation’s text field.
 * Set freetext after manually updateAppearanceStream
 */
@property (nonatomic,assign) CGFloat fontSize;

/**
 * Method to get / set the font color used in the text field of the annotation.
 * Set freetext after manually updateAppearanceStream
 */
@property (nonatomic,strong) CPDFKitPlatformColor *fontColor;

/**
 * Method to get / set the horizontal alignment of text within the bounds of the annotation.
 *
 * @discussion Supported values are NSLeftTextAlignment, NSRightTextAlignment, and NSCenterTextAlignment.
 * Set freetext after manually updateAppearanceStream
 */
@property (nonatomic,assign) NSTextAlignment alignment;

/**
 * Method to get / set the border color used for the form field.
 * Set freetext after manually updateAppearanceStream
 */
@property (nonatomic,strong) CPDFKitPlatformColor *borderColor;

@end

#if TARGET_OS_IPHONE

/**
 * The following constants specify the available line ending styles of a free text callout.
 *
 * @discussion Values correspond to the line ending styles defined by PDF.
 */
typedef NS_ENUM(NSInteger, CPDFFreeTextLineEndingStyle) {
    CPDFFreeTextLineEndingStyleUnknown = -1,
    /** No line ending. */
    CPDFFreeTextLineEndingStyleNone = 0,
    /** An open arrowhead line ending. */
    CPDFFreeTextLineEndingStyleOpenArrow = 1,
    /** A closed arrowhead line ending. */
    CPDFFreeTextLineEndingStyleClosedArrow = 2,
    /** A square line ending. */
    CPDFFreeTextLineEndingStyleSquare = 3,
    /** A circular line ending. */
    CPDFFreeTextLineEndingStyleCircle = 4,
    /** A diamond-shaped line ending. */
    CPDFFreeTextLineEndingStyleDiamond = 5,
    /** A short line perpendicular to the line at its endpoint. */
    CPDFFreeTextLineEndingStyleButt = 6,
    /** A reversed open arrowhead line ending. */
    CPDFFreeTextLineEndingStyleROpenArrow = 7,
    /** A reversed closed arrowhead line ending. */
    CPDFFreeTextLineEndingStyleRClosedArrow = 8,
    /** A short slanted line at the endpoint. */
    CPDFFreeTextLineEndingStyleSlash = 9
};

/**
 * The following constants specify the available free text intentions (/IT).
 *
 * @discussion Values correspond to the free text intentions defined by PDF.
 */
typedef NS_ENUM(NSInteger, CPDFFreeTextIntention) {
    /// Text box.
    CPDFFreeTextIntentionFreeText = 0,
    /// Text box with callout annotation.
    CPDFFreeTextIntentionFreeTextCallout = 1,
    /// Typewriter.
    CPDFFreeTextIntentionFreeTextTypeWriter = 2
};

NS_ASSUME_NONNULL_BEGIN

/**
 * Callout (text box with a leader line) support of free text annotations.
 */
@interface CPDFFreeTextAnnotation (Callout)

/**
 * Returns the callout line points in page coordinates.
 *
 * @return An array of NSValue-wrapped CGPoints (/CL, two or three points, the first one at the line ending). Returns an
 * empty array when there is no callout or the annotation is invalid.
 */
- (NSArray<NSValue *> *)callout;

/**
 * Sets the callout line points in page coordinates.
 *
 * @discussion The appearance stream is updated when the call succeeds.
 * @param callout An array of NSValue-wrapped CGPoints (two or three points, the first one at the line ending). Pass nil
 * or an empty array to clear the callout.
 * @return YES if succeeded.
 */
- (BOOL)setCallout:(nullable NSArray<NSValue *> *)callout;

/**
 * Returns the line ending style of the callout line.
 */
- (CPDFFreeTextLineEndingStyle)lineEndingStyle;

/**
 * Sets the line ending style of the callout line.
 *
 * @discussion The appearance stream is updated when the call succeeds.
 * @return YES if succeeded.
 */
- (BOOL)setLineEndingStyle:(CPDFFreeTextLineEndingStyle)style;

/**
 * Returns the intention of the free text annotation.
 */
- (CPDFFreeTextIntention)intention;

/**
 * Sets the intention of the free text annotation. Use CPDFFreeTextIntentionFreeTextCallout for a callout.
 *
 * @discussion The appearance stream is updated when the call succeeds.
 * @return YES if succeeded.
 */
- (BOOL)setIntention:(CPDFFreeTextIntention)intention;

/**
 * Regenerates the appearance from the shape representation (text box, callout line and line ending) using the given font file.
 *
 * @param fontPath Path of a font file used to render the text, or nil to use the default font lookup.
 * @param fontName Name of the font in fontPath, or nil.
 * @return YES if succeeded.
 */
- (BOOL)updateShapeAppearanceWithFontPath:(nullable NSString *)fontPath fontName:(nullable NSString *)fontName;

@end

NS_ASSUME_NONNULL_END

#endif
