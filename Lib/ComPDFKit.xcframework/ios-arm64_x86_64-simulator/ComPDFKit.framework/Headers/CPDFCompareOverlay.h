//
//  CPDFCompareOverlay.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import <ComPDFKit/CPDFKitPlatform.h>

typedef NS_ENUM(NSInteger, CPDFBlendMode) {
      CPDFBlendModeNormal = 0,
      CPDFBlendModeMultiply,
      CPDFBlendModeScreen,
      CPDFBlendModeOverlay,
      CPDFBlendModeDarken,
      CPDFBlendModeLighten,
      CPDFBlendModeColorDodge,
      CPDFBlendModeColorBurn,
      CPDFBlendModeHardLight,
      CPDFBlendModeSoftLight,
      CPDFBlendModeDifference,
      CPDFBlendModeExclusion,
      CPDFBlendModeHue,
      CPDFBlendModeSaturation,
      CPDFBlendModeColour,
      CPDFBlendModeLuminosity,
      CPDFBlendModeLast = CPDFBlendModeLuminosity,
};

@class CPDFDocument;

@interface CPDFCompareOverlay : NSObject

/**
 * Initialize it with the given two versions of a document.
 * By default, it will generate a comparison document according to the order of pages, starting from the first page of both versions of the document.
 *
 * @param oldDocument The old version of a document
 * @param newDocument The new version of a document.
 */
- (instancetype)initWithOldDocument:(CPDFDocument *)oldDocument
                        newDocument:(CPDFDocument *)newDocument;

/**
 * Initialize it with the given two versions of a document.
 * and indices of the pages on which the points should be selected in both versions of a document.
 *
 * @discussion Page numbers are physical and start at 1 (page labels are not used), e.g. 1,3,5,6-10;
 * spaces are allowed. An empty string selects every page of that document. The selected pages are
 * paired in the given order; selected pages without a partner are kept in the result.
 * An invalid string (0, a page or range outside the document, a reversed range, an empty item,
 * non-numeric text, or only spaces) makes -compare return NO; it no longer falls back to all pages.
 *
 * @param oldDocument The old version of a document
 * @param oldPageRange The page range of the old document, for example: 1,3,5,6-10.
 * @param newDocument The new version of a document.
 * @param newPageString The page range of the new document, for example: 1,3,5,6-10.
 */
- (instancetype)initWithOldDocument:(CPDFDocument *)oldDocument
                       oldPageRange:(NSString *)oldPageString
                        newDocument:(CPDFDocument *)newDocument
                       newPageRange:(NSString *)newPageString;

/**
 * Compares the document.
 *
 * Returns YES on success. Returns NO when the comparison could not be generated, e.g. for an invalid
 * page range; -comparisonDocument then returns nil.
 */
- (BOOL)compare;

/**
 * Sets the color that will be used to replace all strokes in the old version of a document.
 *
 * Returns true on success, false on failure.
 * @param strokeColor RGB color value, range 0-255.
 */
- (BOOL)setOldDocumentStrokeColor:(CPDFKitPlatformColor *)strokeColor;

/**
 * Sets the color that will be used to replace all strokes in the new version of a document.
 *
 * Returns true on success, false on failure.
 * @param strokeColor RGB color value, range 0-255.
 */
- (BOOL)setNewDocumentStrokeColor:(CPDFKitPlatformColor *)strokeColor;

/**
 * Sets the opacity that will be used to replace all strokes in the old version of a document.
 *
 * Returns true on success, false on failure.
 * @param strokeAlpha Opacity value, range 0-1.
 */
- (BOOL)setOldDocumentStrokeOpacity:(CGFloat)strokeAlpha;

/**
 * Sets the opacity that will be used to replace all strokes in the new version of a document.
 *
 * Returns true on success, false on failure.
 * @param strokeAlpha Opacity value, range 0-1.
 */
- (BOOL)setNewDocumentStrokeOpacity:(CGFloat)strokeAlpha;

/**
 * Sets the fill opacity that will be used to replace all strokes in the old version of a document.
 *
 * Returns true on success, false on failure.
 * @param fillAlpha Opacity value, range 0-1.
 */
- (BOOL)setOldDocumentFillOpacity:(CGFloat)fillAlpha;

/**
 * Sets the fill opacity that will be used to replace all strokes in the new version of a document.
 *
 * Returns true on success, false on failure.
 * @param fillAlpha Opacity value, range 0-1.
 */
- (BOOL)setNewDocumentFillOpacity:(CGFloat)fillAlpha;

/**
 * Sets whether the path is filled with white.
 */
- (BOOL)setNoFill:(BOOL)noFill;

/**
 * Sets the blend mode that will be used when overlaying the new version of a document onto the old version.
 *
 * Returns true on success, false on failure.
 * @see CPDFBlendMode
 */
- (BOOL)setBlendMod:(CPDFBlendMode)blendMod;

#if TARGET_OS_IPHONE
/**
 * Sets the pages of the old version of a document to compare, for example: 1,3,5,6-10.
 *
 * @discussion Replaces the old page range passed to -initWithOldDocument:oldPageRange:newDocument:newPageRange:, if any,
 * and does not change the new page range. Takes effect on the next -compare call.
 * @param pageRange The page range, or nil / an empty string to restore the default (the pages in order, starting from the first page).
 * @return YES on success, NO on failure.
 */
- (BOOL)setOldDocumentPageRange:(NSString *)pageRange;

/**
 * Sets the pages of the new version of a document to compare, for example: 1,3,5,6-10.
 *
 * @discussion Replaces the new page range passed to -initWithOldDocument:oldPageRange:newDocument:newPageRange:, if any,
 * and does not change the old page range. Takes effect on the next -compare call.
 * @param pageRange The page range, or nil / an empty string to restore the default (the pages in order, starting from the first page).
 * @return YES on success, NO on failure.
 */
- (BOOL)setNewDocumentPageRange:(NSString *)pageRange;

/**
 * Whether the fill color of paths is replaced with the color of their document version, as the stroke color is.
 *
 * @discussion Default is YES. Takes effect on the next -compare call.
 */
@property (nonatomic,assign) BOOL updatePathFillColor;
#endif

/**
 * Gets the generated comparison document once the user compares both versions of a document.
 *
 * Returns The generated document, or nil before -compare has succeeded.
 */
- (CPDFDocument *)comparisonDocument;

@end
