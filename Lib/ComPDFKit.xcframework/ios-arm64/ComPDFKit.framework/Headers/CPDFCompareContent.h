//
//  CPDFCompareContent.h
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
#import "CPDFCompareResults.h"

typedef NS_OPTIONS(NSUInteger, CPDFCompareType) {
    CPDFCompareTypeText    = 1 << 0,
    CPDFCompareTypeImage   = 1 << 1,
    CPDFCompareTypeAnnot   = 1 << 2,
    CPDFCompareTypePath    = 1 << 3,
    CPDFCompareTypeShading = 1 << 4,
    CPDFCompareTypeAll     = CPDFCompareTypeText | CPDFCompareTypeImage | CPDFCompareTypeAnnot | CPDFCompareTypePath | CPDFCompareTypeShading
};

@class CPDFDocument;

/**
 * Error domain for the whole-document compare methods of CPDFCompareContent.
 */
extern NSErrorDomain const CPDFCompareErrorDomain;

/**
 * Why a whole-document compare failed.
 */
typedef NS_ERROR_ENUM(CPDFCompareErrorDomain, CPDFCompareError) {
    /**
     * The page pairs are invalid: the array is empty, contains an object that is not a
     * CPDFComparePagePair, a pair with both sides set to -1, or an index that is below -1 or not less
     * than the page count of its document. The core also reports this code when it rejects the request.
     */
    CPDFCompareErrorInvalidArgument = 1,
    /** The license does not allow comparing documents, or the comparer was not created. */
    CPDFCompareErrorNotAllowed = 2,
    /** The core failed for another reason. */
    CPDFCompareErrorFailed = 3,
};

/**
 * One old/new page pair for -comparePagePairs:type:error:.
 *
 * Both indices are 0-based physical page indices. Pass -1 on one side to mark a page that only exists in
 * the other document (an old-only page is reported as deleted content, a new-only page as inserted
 * content). At most one side may be -1.
 */
@interface CPDFComparePagePair : NSObject <NSCopying>

/** 0-based page index in the old document, or -1 when the old document has no page in this pair. */
@property (nonatomic, readonly) NSInteger oldPageIndex;

/** 0-based page index in the new document, or -1 when the new document has no page in this pair. */
@property (nonatomic, readonly) NSInteger newPageIndex;

- (instancetype)initWithOldPageIndex:(NSInteger)oldPageIndex
                        newPageIndex:(NSInteger)newPageIndex NS_DESIGNATED_INITIALIZER;

+ (instancetype)pairWithOldPageIndex:(NSInteger)oldPageIndex
                        newPageIndex:(NSInteger)newPageIndex
    NS_SWIFT_UNAVAILABLE("Use init(oldPageIndex:newPageIndex:)");

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

@interface CPDFCompareContent : NSObject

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
 * Specifies pages and types to compare.
 *
 * @param oldPageIndex The 0-based page index in the old document.
 * @param newPageIndex The 0-based page index in the new document.
*/
- (CPDFCompareResults *)compareOldPageIndex:(NSInteger)oldPageIndex
                               newPageIndex:(NSInteger)newPageIndex
                                       type:(CPDFCompareType)type
                            isDrawHighlight:(BOOL)isDrawHighlight;

/**
 * Compares the whole document, pairing pages in order (old page i with new page i, starting from the first
 * page). When one document has more pages, its remaining pages are compared against a missing page.
 *
 * Unlike -compareOldPageIndex:newPageIndex:type:isDrawHighlight:, this is a single core call that neither
 * draws highlights into the documents nor updates the total*Count / maxPagesCount accessors and
 * -saveAsComparisonDocumentWithFilePath:, which only reflect the per-page method. Aggregate counts can be
 * computed from the returned results. The highlight color/opacity setters do not apply, and neither
 * document is modified.
 *
 * @param type  The content to compare. CPDFCompareTypeAll includes paths and shadings; pass a narrower
 *              mask (for example text | image | annot) to skip them.
 * @param error On failure, a CPDFCompareErrorDomain error. Pass NULL if not needed.
 * @return One CPDFCompareResults per compared page pair, in pairing order. Each element's oldPageIndex /
 *         newPageIndex identify the pair (-1 for a missing side). nil on failure.
 */
- (NSArray<CPDFCompareResults *> *)compareDocumentWithType:(CPDFCompareType)type
                                                              error:(NSError **)error
    NS_SWIFT_NAME(compareDocument(type:));

/**
 * Compares the given page pairs in a single core call.
 *
 * Indices are 0-based physical page indices (not page labels); -1 on one side marks a page that exists in
 * only one document. Pairs are compared in array order; a page may appear in several pairs.
 *
 * Invalid input fails with CPDFCompareErrorInvalidArgument and never falls back to comparing all pages:
 * an empty array (use -compareDocumentWithType:error: for all pages), a non-CPDFComparePagePair element, a
 * pair with both sides -1, or an index below -1 or not less than its document's page count.
 *
 * Drawing highlights and the total*Count accessors behave as described for -compareDocumentWithType:error:.
 *
 * @param pairs The page pairs to compare.
 * @param type  The content to compare.
 * @param error On failure, a CPDFCompareErrorDomain error. Pass NULL if not needed.
 * @return One CPDFCompareResults per input pair, in input order. nil on failure.
 */
- (NSArray<CPDFCompareResults *> *)comparePagePairs:(NSArray<CPDFComparePagePair *> *)pairs
                                                        type:(CPDFCompareType)type
                                                       error:(NSError **)error
    NS_SWIFT_NAME(compare(pagePairs:type:));

/**
 * Sets to replace the highlight color.
 */
- (void)setReplaceColor:(CPDFKitPlatformColor *)color;

/**
 * Sets the opacity of the replace highlighted color
 */
- (void)setReplaceOpacity:(CGFloat)opacity;

/**
* Sets to insert the highlight color.
*/
- (void)setInsertColor:(CPDFKitPlatformColor *)color;

/**
 * Sets the opacity of the insert highlighted color
 */
- (void)setInsertOpacity:(CGFloat)opacity;

/**
 * Sets to remove the highlight color.
 */
- (void)setDeleteColor:(CPDFKitPlatformColor *)color;

/**
 * Sets the opacity of the remove highlighted color
 */
- (void)setDeleteOpacity:(CGFloat)opacity;

/**
 * Sets to change the highlight color.
 */
- (void)setChangeColor:(CPDFKitPlatformColor *)color;

/**
 * Sets the opacity of the change highlighted color.
 */
- (void)setChangeOpacity:(CGFloat)opacity;

/**
 * Gets the total count of inserted and deleted annotations across all compared pages.
 */
- (NSInteger)totalAnnotCount;

/**
 * Gets the total count of modified annotations across all compared pages.
 */
- (NSInteger)totalFormatCount;

/**
 * Gets the total count of deleted content across all compared pages.
 */
- (NSInteger)totalDeleteCount;

/**
 * Gets the total count of inserted content across all compared pages.
 */
- (NSInteger)totalInsertCount;

/**
 * Gets the total count of replaced content across all compared pages.
 */
- (NSInteger)totalReplaceCount;

/**
 * Gets the maximum page count recorded by the comparison.
 */
- (NSInteger)maxPagesCount;

/**
 * Saves the comparison document.
 */
- (BOOL)saveAsComparisonDocumentWithFilePath:(NSString *)filePath;

@end
