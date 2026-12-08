//
//  CPDFHeaderFooter.h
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

/**
 * Adds and removes the header & footer.
 */
@interface CPDFHeaderFooter : NSObject

#pragma mark - Accessors

/**
 * Method to get / set the page range of the header & footer by string, such as "0,3,5-7".
 */
@property (nonatomic,strong) NSString *pageString;

/**
 * Method to get / set the margins of the header & footer.
 */
@property (nonatomic,assign) CPDFKitPlatformEdgeInsets margin;

/**
 * Method to get / set the page number offset of the header & footer.
 *
 * @discussion The offset is applied to the page number generated for the page number placeholder in the text, which allows the numbering to start from a value other than the first page. Call -update to apply the change.
 */
@property (nonatomic,assign) NSInteger pageOffset;

/**
 * Method to check whether the document has a header & footer..
 */
@property (nonatomic,assign) BOOL hasHeaderFooter;

/**
 * Gets the text of the header & footer at the specified index.
 */
- (NSString *)textAtIndex:(NSUInteger)index;
/**
 * Sets the text of the header & footer at the specified index.
 */
- (void)setText:(NSString *)text atIndex:(NSUInteger)index;

/**
 * Gets the font color of the header & footer at the specified index.
 */
- (CPDFKitPlatformColor *)textColorAtIndex:(NSUInteger)index;
/**
 * Sets the font color of the header & footer at the specified index.
 */
- (void)setTextColor:(CPDFKitPlatformColor *)color atIndex:(NSUInteger)index;

/**
 * Gets the font size of the header & footer at the specified index.
 */
- (CGFloat)fontSizeAtIndex:(NSUInteger)index;
/**
 * Sets the font size of the header & footer at the specified index.
 */
- (void)setFontSize:(CGFloat)fontSize atIndex:(NSUInteger)index;

/**
 * Gets the font name of the header & footer at the specified index.
 */
- (NSString *)fontNameAtIndex:(NSUInteger)index;
/**
 * Sets the font name of the header & footer at the specified index.
 */
- (void)setFontName:(NSString *)fontName atIndex:(NSUInteger)index;

/**
 * Updates the header & footer.
 */
- (void)update;
/**
 * Reload the header & footer.
 */
- (void)reload;
/**
 * Removes the header & footer.
 */
- (BOOL)clear;

@end

#if TARGET_OS_IPHONE

// returns_nonnull instead of a nullability keyword: this header has no nullability annotations, and a single
// keyword would make clang require one on every pointer in the file (-Wnullability-completeness).
@interface CPDFHeaderFooter (TextRects)

/**
 * Returns the rectangles of the header & footer texts on a page.
 *
 * @discussion Each entry is an NSValue wrapping a CGRect in page space (PDF user space, origin at the bottom-left of
 * the page). Only positions with text are included, in position order (index 0 to 5 as used by -setText:atIndex:),
 * so the array index is not the position index when some positions are empty. The rectangles are computed from the
 * current settings, so they reflect changes not yet applied with -update. Returns an empty array when no position
 * has text or the page index is out of range.
 *
 * C++: pso::pdf::HeaderFooter::GetTextRect(int, std::vector<float>&) (pso/pdf/headerfooter.h:114).
 * @param pageIndex The zero-based page index.
 */
- (NSArray<NSValue *> *)textRectsAtPageIndex:(NSUInteger)pageIndex __attribute__((returns_nonnull));

@end

#endif
