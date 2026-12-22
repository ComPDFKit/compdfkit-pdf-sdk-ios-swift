//
//  CPDFCanvas.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import "CPDFCanvasTypes.h"

NS_ASSUME_NONNULL_BEGIN

@class CPDFDocument;

// Coordinate drawing on PDF pages (PDF Core Canvas).
//
// Coordinates are PDF user space in points with a bottom-left origin. All strings are UTF-8 internally and must
// not contain NUL. Every call is synchronous and serialized with the other ComPDFKit engine calls.
//
// Errors: methods return NO, nil, 0 or an empty value on failure. +[CPDFCanvasDocument lastError] then describes
// the failure of the most recent failed canvas call on the calling thread (status name plus the Core diagnostic).
// No exception is thrown.

#pragma mark - Resources

/// A font registered in one canvas document. Borrowed: valid until the owning document is released.
@interface CPDFCanvasFont : NSObject
@property (nonatomic, readonly) uint64_t resourceHandle NS_SWIFT_NAME(handle);
@property (nonatomic, readonly) uint64_t documentHandle;
- (instancetype)init NS_UNAVAILABLE;
@end

/// An image registered in one canvas document; it can be drawn any number of times on that document's pages.
@interface CPDFCanvasImage : NSObject
@property (nonatomic, readonly) uint64_t resourceHandle NS_SWIFT_NAME(handle);
@property (nonatomic, readonly) uint64_t documentHandle;
- (instancetype)init NS_UNAVAILABLE;
@end

/// A form XObject created by -[CPDFCanvas convertToFormWithName:].
@interface CPDFCanvasForm : NSObject
@property (nonatomic, readonly) uint64_t resourceHandle NS_SWIFT_NAME(handle);
@property (nonatomic, readonly) uint64_t documentHandle;
- (instancetype)init NS_UNAVAILABLE;
@end

#pragma mark - Drawing shared by both canvas kinds

/// Drawing calls common to standalone pages (CPDFCanvas) and native document pages (CPDFPageCanvas).
/// Clip and transform stacks belong to the page; every successful push needs a matching pop before saving or
/// committing.
@interface CPDFCanvasBase : NSObject

- (instancetype)init NS_UNAVAILABLE;

/// YES while the wrapper still holds a canvas. It does not tell whether the Core still accepts it.
@property (nonatomic, readonly) BOOL isValid;

/// Drops this wrapper's canvas reference. It neither saves, commits nor closes a native page canvas.
- (void)releaseReference NS_SWIFT_NAME(release());

- (BOOL)drawTextLine:(NSString *)text font:(CPDFCanvasFont *)font size:(float)size origin:(CPDFCanvasPoint)origin color:(CPDFCanvasColor)color NS_SWIFT_NAME(drawTextLine(_:_:_:_:_:));
- (BOOL)drawTextLine:(NSString *)text font:(CPDFCanvasFont *)font size:(float)size origin:(CPDFCanvasPoint)origin paint:(CPDFCanvasTextPaint *)paint NS_SWIFT_NAME(drawTextLine(_:_:_:_:_:));

- (BOOL)drawGlyphs:(CPDFCanvasGlyphRun *)run NS_SWIFT_NAME(drawGlyphs(_:));
- (BOOL)drawGlyphs:(CPDFCanvasGlyphRun *)run paint:(CPDFCanvasTextPaint *)paint NS_SWIFT_NAME(drawGlyphs(_:_:));

- (BOOL)drawImage:(CPDFCanvasImage *)image box:(CPDFCanvasBox)box NS_SWIFT_NAME(drawImage(_:_:));
- (BOOL)drawImage:(CPDFCanvasImage *)image box:(CPDFCanvasBox)box opacity:(float)opacity NS_SWIFT_NAME(drawImage(_:_:_:));
- (BOOL)drawImage:(CPDFCanvasImage *)image box:(CPDFCanvasBox)box opacity:(float)opacity blend:(uint32_t)blend NS_SWIFT_NAME(drawImage(_:_:_:_:));
/// The matrix maps the image unit square to the page.
- (BOOL)drawImage:(CPDFCanvasImage *)image matrix:(CPDFCanvasMatrix)matrix NS_SWIFT_NAME(drawImage(_:_:));
- (BOOL)drawImage:(CPDFCanvasImage *)image matrix:(CPDFCanvasMatrix)matrix opacity:(float)opacity NS_SWIFT_NAME(drawImage(_:_:_:));
- (BOOL)drawImage:(CPDFCanvasImage *)image matrix:(CPDFCanvasMatrix)matrix opacity:(float)opacity blend:(uint32_t)blend NS_SWIFT_NAME(drawImage(_:_:_:_:));

/// Without a paint, the path is filled opaque black.
- (BOOL)drawPath:(NSArray<CPDFCanvasPathSegment *> *)segments NS_SWIFT_NAME(drawPath(_:));
- (BOOL)drawPath:(NSArray<CPDFCanvasPathSegment *> *)segments paint:(CPDFCanvasPaint *)paint NS_SWIFT_NAME(drawPath(_:_:));
- (BOOL)drawPathWithBuilder:(CPDFCanvasPathBuilder *)builder NS_SWIFT_NAME(drawPath(_:));
- (BOOL)drawPathWithBuilder:(CPDFCanvasPathBuilder *)builder paint:(CPDFCanvasPaint *)paint NS_SWIFT_NAME(drawPath(_:_:));

/// Native device colors (DeviceGray / DeviceRGB / DeviceCMYK); opacity is separate from the color.
- (BOOL)drawPathWithPaint:(NSArray<CPDFCanvasPathSegment *> *)segments paint:(CPDFCanvasPathPaint *)paint NS_SWIFT_NAME(drawPathWithPaint(_:_:));
- (BOOL)drawPathWithPaintBuilder:(CPDFCanvasPathBuilder *)builder paint:(CPDFCanvasPathPaint *)paint NS_SWIFT_NAME(drawPathWithPaint(_:_:));

- (BOOL)drawGradient:(CPDFCanvasGradient *)gradient NS_SWIFT_NAME(drawGradient(_:));

/// `fillRule`: 0 nonzero (default), 1 even-odd.
- (BOOL)pushClip:(NSArray<CPDFCanvasPathSegment *> *)segments NS_SWIFT_NAME(pushClip(_:));
- (BOOL)pushClip:(NSArray<CPDFCanvasPathSegment *> *)segments fillRule:(uint32_t)fillRule NS_SWIFT_NAME(pushClip(_:_:));
- (BOOL)pushClipWithBuilder:(CPDFCanvasPathBuilder *)builder NS_SWIFT_NAME(pushClip(_:));
- (BOOL)pushClipWithBuilder:(CPDFCanvasPathBuilder *)builder fillRule:(uint32_t)fillRule NS_SWIFT_NAME(pushClip(_:_:));
- (BOOL)popClip;
/// The new matrix applies first, then the outer ones.
- (BOOL)pushTransform:(CPDFCanvasMatrix)transform NS_SWIFT_NAME(pushTransform(_:));
- (BOOL)popTransform;

@end

#pragma mark - Standalone canvas page

/// A page of a CPDFCanvasDocument. It holds its own reference to the document, so it stays usable after the
/// CPDFCanvasDocument object that returned it is released.
@interface CPDFCanvas : CPDFCanvasBase

/// Borrowed page resource handle; 0 after -releaseReference, -removePage or -convertToFormWithName:.
@property (nonatomic, readonly) uint64_t pageHandle NS_SWIFT_NAME(handle);
/// Borrowed document token (the same value as -[CPDFCanvasDocument documentHandle]); 0 when released.
@property (nonatomic, readonly) uint64_t documentHandle;

/// Optional Layout extensions of the PDF Core in use.
+ (CPDFCanvasLayoutCapabilities)getLayoutCapabilities NS_SWIFT_NAME(getLayoutCapabilities());

/// Like -drawGlyphs:paint:, and also writes /ActualText for runs that contain the missing glyph (GID 0) and a
/// non-empty source text. Needs CPDFCanvasLayoutCapabilitiesActualText.
- (BOOL)drawGlyphsWithActualText:(CPDFCanvasGlyphRun *)run paint:(CPDFCanvasTextPaint *)paint NS_SWIFT_NAME(drawGlyphsWithActualText(_:_:));

/// Returns an all-zero box on failure.
- (CPDFCanvasBox)getPageBox:(CPDFCanvasPageBox)kind NS_SWIFT_NAME(getPageBox(_:));
- (BOOL)setPageBox:(CPDFCanvasPageBox)kind box:(CPDFCanvasBox)box NS_SWIFT_NAME(setPageBox(_:_:));
/// A multiple of 90 degrees; it is normalized to 0, 90, 180 or 270.
- (BOOL)rotatePage:(int32_t)degrees NS_SWIFT_NAME(rotate(_:));
/// Removes the page from its document. On success this canvas is released.
- (BOOL)removePage NS_SWIFT_NAME(remove());
/// Extracted page text (commits pending content first). nil on failure.
- (nullable NSString *)getText NS_SWIFT_NAME(getText());
/// Renders the page into a BGRA8 buffer on white. `buffer` must hold at least `stride * height` bytes and
/// `stride >= width * 4`.
- (BOOL)render:(int32_t)width height:(int32_t)height buffer:(NSMutableData *)buffer stride:(uint32_t)stride NS_SWIFT_NAME(render(_:_:_:_:));
/// Adds a named destination at `point` on this page; `zoom` 0 keeps the viewer zoom.
- (BOOL)addDestination:(NSString *)name point:(CPDFCanvasPoint)point zoom:(float)zoom NS_SWIFT_NAME(addDestination(_:_:_:));
- (BOOL)addLink:(CPDFCanvasLink *)link NS_SWIFT_NAME(addLink(_:));
/// Converts this page into a reusable form XObject and consumes the page: on success the page leaves the
/// document and this canvas is released. A non-empty `name` (ASCII letters and digits, at most 127 bytes) wraps
/// the form content in a marked-content sequence of that tag and needs CPDFCanvasLayoutCapabilitiesMarkedForms.
- (nullable CPDFCanvasForm *)convertToFormWithName:(nullable NSString *)name NS_SWIFT_NAME(convertToForm(_:));
- (BOOL)drawForm:(CPDFCanvasForm *)form matrix:(CPDFCanvasMatrix)matrix NS_SWIFT_NAME(drawForm(_:_:));

@end

#pragma mark - Native page canvas

/// A canvas on an existing page of a CPDFDocument, from -[CPDFDocument createCanvasAtIndex:]. It keeps the
/// CPDFDocument alive. Draw, balance the scope/clip/transform stacks, -commitContent, then -[CPDFDocument
/// closeCanvasAtIndex:]. While any page canvas is open the document refuses page-tree changes, and saving fails
/// while a page has uncommitted drawing.
@interface CPDFPageCanvas : CPDFCanvasBase

/// 0-based page index the canvas was created for.
@property (nonatomic, readonly) NSUInteger pageIndex;

/// Document-scoped resources; they can be reused on the document's other pages.
- (nullable CPDFCanvasFont *)standardFont:(NSString *)name NS_SWIFT_NAME(standardFont(_:));
- (nullable CPDFCanvasFont *)embedFont:(NSData *)data NS_SWIFT_NAME(embedFont(_:));
- (nullable CPDFCanvasFont *)embedFont:(NSData *)data face:(int32_t)face NS_SWIFT_NAME(embedFont(_:_:));
- (nullable CPDFCanvasImage *)embedImage:(NSData *)data description:(CPDFCanvasImageDesc *)description NS_SWIFT_NAME(embedImage(_:_:));

/// Pushes the current stroke color and line width used by -strokePath:. Geometry, clip and transform are not scoped.
- (BOOL)beginScope;
- (BOOL)endScope;
- (BOOL)setScopedStrokeColor:(CPDFCanvasColor)color NS_SWIFT_NAME(setStrokeColor(_:));
/// Finite and non-negative; 0 is the thinnest device line.
- (BOOL)setScopedLineWidth:(float)width NS_SWIFT_NAME(setLineWidth(_:));
/// Strokes a complete path (starting with a move) with the current scoped style.
- (BOOL)strokePath:(NSArray<CPDFCanvasPathSegment *> *)segments NS_SWIFT_NAME(strokePath(_:));
- (BOOL)strokePathWithBuilder:(CPDFCanvasPathBuilder *)builder NS_SWIFT_NAME(strokePath(_:));
/// Writes this page's drawing into its /Contents (nothing is written to disk). All stacks must be balanced.
- (BOOL)commitContent NS_SWIFT_NAME(commit());

@end

#pragma mark - Standalone canvas document

/// A PDF built from coordinates, independent of CPDFDocument. Owns one Core document reference until -release.
@interface CPDFCanvasDocument : NSObject

- (instancetype)init NS_UNAVAILABLE;

/// A new empty document.
+ (nullable instancetype)createDocument NS_SWIFT_NAME(create());
/// Opens a PDF file; pass nil for no password.
+ (nullable instancetype)openWithPath:(NSString *)path password:(nullable NSString *)password NS_SWIFT_NAME(open(_:_:));
/// Takes a new reference to an existing Core document token (for example a borrowed -documentHandle). The caller's own
/// reference is unaffected.
+ (nullable instancetype)retainHandle:(uint64_t)handle NS_SWIFT_NAME(retain(_:));
/// A second, independent wrapper of the same document.
- (nullable CPDFCanvasDocument *)retainReference NS_SWIFT_NAME(retain());
/// Releases a token returned by -detachHandle.
+ (BOOL)releaseDetached:(uint64_t)token NS_SWIFT_NAME(releaseDetached(_:));
/// Diagnostic of the most recent failed canvas call on this thread; empty if none.
+ (NSString *)lastError NS_SWIFT_NAME(lastError());

/// Borrowed document token; 0 once released or detached.
@property (nonatomic, readonly) uint64_t documentHandle NS_SWIFT_NAME(handle);
/// Hands this wrapper's reference to the caller (release it with +releaseDetached:) and empties the wrapper.
- (uint64_t)detachHandle NS_SWIFT_NAME(detach());
/// Releases this wrapper's reference. Canvases obtained from the document keep their own references.
- (void)releaseReference NS_SWIFT_NAME(release());

/// Number of pages, or -1 on failure.
@property (nonatomic, readonly) NSInteger numberOfPages NS_SWIFT_NAME(pageCount);
- (nullable CPDFCanvas *)addPage:(float)width height:(float)height NS_SWIFT_NAME(addPage(_:_:));
- (nullable CPDFCanvas *)at:(int32_t)index NS_SWIFT_NAME(at(_:));

/// One of the PDF standard 14 fonts, e.g. "Helvetica".
- (nullable CPDFCanvasFont *)standardFont:(NSString *)name NS_SWIFT_NAME(standardFont(_:));
/// Registers a font program; `face` selects a face of a collection (TTC), 0-based.
- (nullable CPDFCanvasFont *)embedFont:(NSData *)data NS_SWIFT_NAME(embedFont(_:));
- (nullable CPDFCanvasFont *)embedFont:(NSData *)data face:(int32_t)face NS_SWIFT_NAME(embedFont(_:_:));
- (nullable CPDFCanvasImage *)embedImage:(NSData *)data description:(CPDFCanvasImageDesc *)description NS_SWIFT_NAME(embedImage(_:_:));

/// Font queries. Values are as reported by the Core; failures return zero / nil.
- (CPDFCanvasFontMetrics)getFontMetrics:(CPDFCanvasFont *)font NS_SWIFT_NAME(getFontMetrics(_:));
- (nullable NSString *)getFontName:(CPDFCanvasFont *)font NS_SWIFT_NAME(getFontName(_:));
/// Glyph id (embedded fonts) or char code (standard fonts) for a Unicode scalar; 0 when missing or on failure.
- (uint32_t)getFontCharCode:(CPDFCanvasFont *)font unicode:(uint32_t)unicode NS_SWIFT_NAME(getFontCharCode(_:_:));
/// Unscaled advance of a glyph id / char code.
- (float)getFontAdvance:(CPDFCanvasFont *)font glyph:(uint32_t)glyph NS_SWIFT_NAME(getFontAdvance(_:_:));
/// Width of `text` in points at `size`.
- (float)measureText:(CPDFCanvasFont *)font size:(float)size text:(NSString *)text NS_SWIFT_NAME(measureText(_:_:_:));

- (BOOL)setDocumentInfo:(CPDFCanvasDocumentInfo *)info NS_SWIFT_NAME(setDocumentInfo(_:));
/// Writes (or with nil / empty XML clears) the catalog metadata stream named `key`, e.g. "Metadata".
- (BOOL)setMetadata:(NSString *)key xml:(nullable NSString *)xml NS_SWIFT_NAME(setMetadata(_:_:));
/// Commits pending page content without saving.
- (BOOL)commitContent NS_SWIFT_NAME(commit());

/// `pdfVersion` is the version times ten (10-17 for PDF 1.0-1.7, 20 for PDF 2.0). Defaults: 20, subset fonts.
- (BOOL)saveToPath:(NSString *)path NS_SWIFT_NAME(save(_:));
- (BOOL)saveToPath:(NSString *)path pdfVersion:(uint32_t)pdfVersion subsetFonts:(BOOL)subsetFonts NS_SWIFT_NAME(save(_:_:_:));
- (nullable NSData *)saveMemory NS_SWIFT_NAME(saveMemory());
- (nullable NSData *)saveMemory:(uint32_t)pdfVersion subsetFonts:(BOOL)subsetFonts NS_SWIFT_NAME(saveMemory(_:_:));

/// Hands the Core document over to a new CPDFDocument without saving or reparsing it (no serialization, no
/// intermediate file). The returned document can be viewed, edited, saved, and drawn on with the
/// CPDFDocument (Canvas) methods; it has no documentURL, so its first save must be a full save to an explicit
/// URL (-writeToURL:isSaveFontSubset:).
///
/// One-shot: on success this wrapper is consumed. It then behaves as released (documentHandle is 0, every call
/// fails), and font, image and form tokens obtained from it must no longer be used.
///
/// Fails (returns nil, records +lastError, and leaves this wrapper and its content untouched, so the call can
/// be retried) when:
/// - the wrapper is already released, detached or converted;
/// - any other reference to the document is alive (PSO_E_BUSY): a CPDFCanvas page object that was not released
///   (including a page with drawing in progress), a second wrapper from -retainReference / +retainHandle:, or an
///   unreleased -detachHandle token. Release every page canvas first (-[CPDFCanvasBase releaseReference]); drawing
///   on released pages is carried over even without -commitContent;
/// - the document was opened from a file (+openWithPath:password:, PSO_E_UNSUPPORTED); only documents created
///   with +createDocument can be handed over. Use -saveMemory with -[CPDFDocument initWithData:] instead;
/// - ComPDFKit is not authorized.
/// The returned document is independent of the canvas API's reference counting and is freed with it.
- (nullable CPDFDocument *)convertToDocument NS_SWIFT_NAME(toDocument());

@end

NS_ASSUME_NONNULL_END
