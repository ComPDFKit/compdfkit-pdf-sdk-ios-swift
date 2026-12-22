//
//  CPDFCompareResults.h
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

typedef NS_ENUM(NSInteger, CPDFCompareResultType) {
      CPDFCompareResultTypeNone = 0,
      CPDFCompareResultTypeDelete,
      CPDFCompareResultTypeInsert,
      CPDFCompareResultTypeReplace,
      CPDFCompareResultTypeChange,
      CPDFCompareResultTypeAnnotInsert,
      CPDFCompareResultTypeAnnotModified,
      CPDFCompareResultTypeAnnotDeleted,
};

@interface CPDFCompareResult : NSObject

/**
* Gets the type of a result of comparing content.
*/
- (CPDFCompareResultType)type;

/**
 * Gets a page index that compares the contents of the old document.
 */
- (NSInteger)oldPageIndex;

/**
 * Gets a page index that compares the contents of the new document.
 */
- (NSInteger)newPageIndex;

/**
 * Gets the page range of the old document content comparison results.
 */
- (CGRect)oldBounds;

/**
 * Gets the page range of the new document content comparison results.
 */
- (CGRect)newBounds;

@end

@interface CPDFCompareResults : NSObject

/**
 * Gets the 0-based page index in the old document that this result was produced for.
 *
 * @discussion -1 when the old document has no page in this pair (a page that only exists in the new
 * document, see CPDFComparePagePair).
 */
- (NSInteger)oldPageIndex;

/**
 * Gets the 0-based page index in the new document that this result was produced for.
 *
 * @discussion -1 when the new document has no page in this pair (a page that only exists in the old
 * document, see CPDFComparePagePair).
 */
- (NSInteger)newPageIndex;

/**
 * Gets an array of results for all text compared in the document version.
 */
- (NSArray <CPDFCompareResult *>*)textResults;

/**
 * Gets an array of results for all image compared in the document version.
 */
- (NSArray <CPDFCompareResult *>*)imageResults;

/**
 * Gets an array of results for all annotation compared in the document version.
 *
 * Each element describes an annotation that was inserted, modified, or deleted
 * between the old and new document versions.
 */
- (NSArray <CPDFCompareResult *>*)annotResults;

/**
 * Gets an array of results for all vector paths compared in the document version.
 *
 * @discussion Only filled when CPDFCompareTypePath is included in the compare type.
 */
- (NSArray <CPDFCompareResult *>*)pathResults;

/**
 * Gets an array of results for all shadings (gradients) compared in the document version.
 *
 * @discussion Only filled when CPDFCompareTypeShading is included in the compare type.
 */
- (NSArray <CPDFCompareResult *>*)shadingResults;

/**
* Gets the count of removal.
*/
- (NSInteger)deleteCount;

/**
* Gets the count of insert.
*/
- (NSInteger)insertCount;

/**
* Gets the count of replacement.
*/
- (NSInteger)replaceCount;

/**
 * Gets the count of inserted annotations.
 */
- (NSInteger)annotInsertCount;

/**
 * Gets the count of modified annotations.
 */
- (NSInteger)annotModifiedCount;

/**
 * Gets the count of deleted annotations.
 */
- (NSInteger)annotDeletedCount;

@end
