//
//  CPDFSelection.h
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
#import <ComPDFKit/CPDFMarkupAnnotation.h>

@class CPDFPage;

/**
 * The state of a content-editing search result, captured when the search ran.
 * Read it from the editSearchStatus property of a search result selection.
 */
typedef NS_ENUM(NSInteger, CPDFEditSearchResultStatus) {
    /** The result can be replaced. */
    CPDFEditSearchResultStatusReplaceable = 0,
    /** The result cannot be mapped back to editable text and cannot be replaced. */
    CPDFEditSearchResultStatusUnmappable,
    /** The editable text no longer matches the searched text. */
    CPDFEditSearchResultStatusTextMismatch,
    /** The result has already been replaced. */
    CPDFEditSearchResultStatusConsumed,
    /** The page text changed after the search ran; search again. */
    CPDFEditSearchResultStatusStale
};

/**
 * A CPDFSelection object identifies a contiguous or noncontiguous selection of text in a PDF document.
 */
@interface CPDFSelection : NSObject

- (instancetype)initWithPage:(CPDFPage *)page rect:(CGRect)rect;

#pragma mark - Accessors

/**
 * Returns the page where the selection is located.
 */
@property (nonatomic,readonly) CPDFPage *page;

/**
 * Returns the bounds of the selection on the page.
 *
 * @discussion The selection rectangle is given in page space. Page space is a coordinate system with the origin at the lower-left corner of the current page.
 */
@property (nonatomic,readonly) CGRect bounds;

/**
 * Returns a range of contiguous text on the page.
 */
@property (nonatomic,readonly) NSRange range;

@property (nonatomic,readonly) NSArray<NSValue *> *transformedQuadPoints;

/**
 * Returns an array of selections, one for each line of text covered by the receiver.
 *
 * @discussion If you call this method on a CPDFSelection object that represents a paragraph, for example,
 * selectionsByLine returns an array that contains one CPDFSelection object for each line of text in the paragraph.
 */
@property (nonatomic,readonly) NSArray<CPDFSelection *> *selectionsByLine;

/**
 * Returns an NSString object representing the text contained in the selection (may contain linefeed characters).
 */
- (NSString *)string;

/**
 * The markup type used for real-time selection preview rendering.
 *
 * @discussion Set this property to control the visual style of the selection preview.
 * Supported types include highlight, underline, strikeout, and squiggly.
 * The default value is \c CPDFMarkupTypeHighlight.
 *
 * @see CPDFMarkupType
 */
@property (nonatomic,assign) CPDFMarkupType markupType;

/**
 * The color used to long press to select.
 *
 * @discussion Default is a light blue color.
 */
@property (nonatomic,strong) CPDFKitPlatformColor * _Nullable selectionColor;

/**
 * The state of this result when it was found by a content-editing search.
 *
 * @discussion Only meaningful for selections returned by the content-editing search methods of CPDFDocument
 * (for example findEditAllPageString:withOptions: and startFindEditTextFromPage:withString:options:).
 * The value is a snapshot taken when the search ran: undo, redo, any edit of the page or a new search on the page
 * make the result outdated, and the replace methods then search the page again.
 * For any other selection the value is CPDFEditSearchResultStatusUnmappable.
 *
 * @see CPDFEditSearchResultStatus
 */
@property (nonatomic,readonly) CPDFEditSearchResultStatus editSearchStatus;

/**
 * Whether this content-editing search result could be replaced when the search ran.
 *
 * @discussion YES only for a content-editing search result whose editSearchStatus is CPDFEditSearchResultStatusReplaceable.
 * replaceAllEditTextWithString:toReplaceString: skips results that are not replaceable.
 */
@property (nonatomic,readonly) BOOL isReplaceable;

@end
