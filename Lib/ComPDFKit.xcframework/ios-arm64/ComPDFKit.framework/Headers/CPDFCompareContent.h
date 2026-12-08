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
*/
- (CPDFCompareResults *)compareOldPageIndex:(NSInteger)oldPageIndex
                               newPageIndex:(NSInteger)newPageIndex
                                       type:(CPDFCompareType)type
                            isDrawHighlight:(BOOL)isDrawHighlight;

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
