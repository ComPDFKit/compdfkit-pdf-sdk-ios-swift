//
//  CPDFDocument+Canvas.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import "CPDFDocument.h"
#import "CPDFCanvas.h"

NS_ASSUME_NONNULL_BEGIN

/// Coordinate drawing on existing pages (PDF Core page canvas).
///
/// Workflow: create a canvas for a page, draw, balance the scope/clip/transform stacks, -[CPDFPageCanvas commitContent],
/// then -closeCanvasAtIndex:, and save the document as usual. Rules enforced by the SDK and the Core:
/// - One canvas per page; creating a second one fails (use -getCanvasAtIndex:).
/// - While any canvas of the document is open, page insertion, removal, moving, exchange and import fail.
/// - Saving fails while a page has uncommitted drawing or unbalanced stacks.
/// - Encrypted documents without change permission and pages in a content-editing session are refused.
/// Failures return nil / NO and are described by +[CPDFCanvasDocument lastError].
@interface CPDFDocument (Canvas)

/// Creates a foreground canvas for the 0-based page `index`.
- (nullable CPDFPageCanvas *)createCanvasAtIndex:(NSUInteger)index NS_SWIFT_NAME(createCanvas(_:));
/// `placement` decides whether the drawing paints above or below the existing page content; it is fixed until close.
- (nullable CPDFPageCanvas *)createCanvasAtIndex:(NSUInteger)index placement:(CPDFCanvasPlacement)placement NS_SWIFT_NAME(createCanvas(_:_:));
/// Another wrapper of the page's open canvas; it shares the canvas state. nil if no canvas is open on the page.
- (nullable CPDFPageCanvas *)getCanvasAtIndex:(NSUInteger)index NS_SWIFT_NAME(getCanvas(_:));
/// Closes an idle (committed, balanced) canvas and invalidates all its wrappers. The page itself stays.
- (BOOL)closeCanvasAtIndex:(NSUInteger)index NS_SWIFT_NAME(closeCanvas(_:));
/// YES while at least one page canvas of this document is open.
@property (nonatomic, readonly) BOOL hasOpenCanvas;

@end

NS_ASSUME_NONNULL_END
