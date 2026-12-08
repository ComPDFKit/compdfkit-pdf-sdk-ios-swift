//
//  CPDFBookmark.h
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

@class CPDFDocument;

@interface CPDFBookmark : NSObject

#pragma mark - Accessors

/**
 * Returns the document with which the bookmark is associated.
 */
@property (nonatomic,readonly) CPDFDocument *document;

/**
 * Method to get / set the page index that the bookmark refers to.
 *
 * @discussion Setting an index outside [0, pageCount) is ignored. Returns -1 when the bookmark is not associated with a document.
 */
@property (nonatomic,assign) NSInteger pageIndex;

/**
 * Method to get / set the label for the bookmark.
 */
@property (nonatomic,strong) NSString *label;

/**
 * Method to get / set the date for the bookmark.
 */
@property (nonatomic,strong) NSDate *date;

@end
