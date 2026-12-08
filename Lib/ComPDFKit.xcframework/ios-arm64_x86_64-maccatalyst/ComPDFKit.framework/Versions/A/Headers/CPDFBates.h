//
//  CPDFBates.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import <ComPDFKit/CPDFHeaderFooter.h>

/**
 * Adds and removes the bates numbers.
 */
@interface CPDFBates : CPDFHeaderFooter

/**
 * Method to check whether the document has a bates.
 */
@property (nonatomic,assign) BOOL hasBates;

@end

#if TARGET_OS_IPHONE

@interface CPDFBates (Reversed)

/**
 * Sets whether the Bates number at a position counts down instead of up.
 *
 * @discussion index is the text position (0 to 5, as used by -setText:atIndex:), not a page index; other values are
 * ignored. Call -update to apply the change, then save the document.
 *
 * C++: pso::pdf::HeaderFooter::SetReversed(size_t, bool) (pso/pdf/headerfooter.h:96).
 */
- (void)setReversed:(BOOL)reversed atIndex:(NSUInteger)index;

/**
 * Returns whether the Bates number at a position counts down. NO for an index outside 0 to 5.
 */
- (BOOL)isReversedAtIndex:(NSUInteger)index;

@end

#endif
