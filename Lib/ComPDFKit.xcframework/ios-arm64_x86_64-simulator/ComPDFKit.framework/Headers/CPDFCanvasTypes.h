//
//  CPDFCanvasTypes.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

#pragma mark - Plain value types

/// A point in PDF user space (points, bottom-left origin, Y up).
typedef struct CPDFCanvasPoint {
    float x, y;
} CPDFCanvasPoint;

/// A rectangle given by its edges in PDF user space. Valid boxes have `left < right` and `bottom < top`.
typedef struct CPDFCanvasBox {
    float left, bottom, right, top;
} CPDFCanvasBox;

/// An affine transform: `x' = a*x + c*y + e`, `y' = b*x + d*y + f`.
typedef struct CPDFCanvasMatrix {
    float a, b, c, d, e, f;
} CPDFCanvasMatrix;

/// An RGBA color; every channel is in [0, 1].
typedef struct CPDFCanvasColor {
    float r, g, b, a;
} CPDFCanvasColor;

/// Stroke style. Lengths are in points. `cap`: 0 butt, 1 round, 2 square. `join`: 0 miter, 1 round, 2 bevel.
/// `dashCount` (0...8) entries of `dash0`...`dash7` are used; 0 means a solid line.
typedef struct CPDFCanvasStroke {
    float width, miterLimit, dashPhase;
    uint32_t cap, join, dashCount;
    float dash0, dash1, dash2, dash3, dash4, dash5, dash6, dash7;
} CPDFCanvasStroke;

/// Font metrics as reported by the PDF Core (see the Core documentation for units).
typedef struct CPDFCanvasFontMetrics {
    float unitsPerEm, ascent, descent, xHeight, capHeight, lineGap;
} CPDFCanvasFontMetrics;

FOUNDATION_EXPORT CPDFCanvasPoint CPDFCanvasPointMake(float x, float y);
FOUNDATION_EXPORT CPDFCanvasBox CPDFCanvasBoxMake(float left, float bottom, float right, float top);
FOUNDATION_EXPORT CPDFCanvasColor CPDFCanvasColorMake(float r, float g, float b, float a);
FOUNDATION_EXPORT CPDFCanvasMatrix CPDFCanvasMatrixMake(float a, float b, float c, float d, float e, float f);
/// The identity matrix.
FOUNDATION_EXPORT CPDFCanvasMatrix CPDFCanvasMatrixIdentity(void) NS_SWIFT_NAME(CPDFCanvasMatrix.identity());

#pragma mark - Enumerations

/// Paint order of a page canvas relative to the existing page contents (annotations are not affected).
typedef NS_ENUM(NSInteger, CPDFCanvasPlacement) {
    CPDFCanvasPlacementForeground = 0,
    CPDFCanvasPlacementBackground = 1,
};

typedef NS_ENUM(NSInteger, CPDFCanvasPageBox) {
    CPDFCanvasPageBoxMedia = 0,
    CPDFCanvasPageBoxCrop,
    CPDFCanvasPageBoxBleed,
    CPDFCanvasPageBoxTrim,
    CPDFCanvasPageBoxArt,
};

typedef NS_ENUM(NSInteger, CPDFCanvasLinkAction) {
    CPDFCanvasLinkActionUri = 0,
    CPDFCanvasLinkActionGoTo,
    CPDFCanvasLinkActionGoToRemote,
    CPDFCanvasLinkActionLaunch,
    CPDFCanvasLinkActionJavaScript,
    CPDFCanvasLinkActionNamed,
};

/// Link highlight mode (/H). Invert is the PDF default and is not written.
typedef NS_ENUM(NSInteger, CPDFCanvasLinkHighlight) {
    CPDFCanvasLinkHighlightInvert = 0,
    CPDFCanvasLinkHighlightNone,
    CPDFCanvasLinkHighlightOutline,
    CPDFCanvasLinkHighlightPush,
};

/// How an arc starts: a new subpath, or a straight line from the current point.
typedef NS_ENUM(NSInteger, CPDFCanvasArcConnection) {
    CPDFCanvasArcConnectionMoveTo = 0,
    CPDFCanvasArcConnectionLineTo,
};

typedef NS_ENUM(NSInteger, CPDFCanvasColorSpace) {
    CPDFCanvasColorSpaceDeviceGray = 0,
    CPDFCanvasColorSpaceDeviceRGB,
    CPDFCanvasColorSpaceDeviceCMYK,
};

/// Optional Layout extensions of the installed PDF Core.
typedef NS_OPTIONS(NSUInteger, CPDFCanvasLayoutCapabilities) {
    CPDFCanvasLayoutCapabilitiesNone = 0,
    /// -drawGlyphsWithActualText:paint: is available.
    CPDFCanvasLayoutCapabilitiesActualText = 1 << 0,
    /// -convertToFormWithName: accepts a marked-content tag.
    CPDFCanvasLayoutCapabilitiesMarkedForms = 1 << 1,
};

#pragma mark - Object value types

/// A native device color (DeviceGray, DeviceRGB or DeviceCMYK) used by path paints.
/// Gray reads `component0`; RGB reads components 0-2; CMYK reads components 0-3 (cyan, magenta, yellow, black).
@interface CPDFCanvasDeviceColor : NSObject <NSCopying>
@property (nonatomic, assign) CPDFCanvasColorSpace colorSpace NS_SWIFT_NAME(space);
@property (nonatomic, assign) float component0;
@property (nonatomic, assign) float component1;
@property (nonatomic, assign) float component2;
@property (nonatomic, assign) float component3;
/// 0 is black, 1 is white.
+ (instancetype)gray:(float)gray NS_SWIFT_NAME(gray(_:));
+ (instancetype)rgbWithRed:(float)red green:(float)green blue:(float)blue NS_SWIFT_NAME(rgb(_:_:_:));
+ (instancetype)cmykWithCyan:(float)cyan magenta:(float)magenta yellow:(float)yellow black:(float)black NS_SWIFT_NAME(cmyk(_:_:_:_:));
@end

/// One path segment. `verb`: 0 move to `p0`, 1 line to `p0`, 2 cubic (`p0`, `p1` controls, `p2` end), 3 close.
@interface CPDFCanvasPathSegment : NSObject <NSCopying>
@property (nonatomic, assign) uint32_t verb;
@property (nonatomic, assign) CPDFCanvasPoint p0;
@property (nonatomic, assign) CPDFCanvasPoint p1;
@property (nonatomic, assign) CPDFCanvasPoint p2;
- (instancetype)initWithVerb:(uint32_t)verb p0:(CPDFCanvasPoint)p0 p1:(CPDFCanvasPoint)p1 p2:(CPDFCanvasPoint)p2 NS_SWIFT_NAME(init(verb:p0:p1:p2:));
@end

/// Fill/stroke style of a path in RGBA. `fillRule`: 0 nonzero, 1 even-odd. `blend`: 0 Normal ... 15 Luminosity.
/// `transform` applies to this path only.
@interface CPDFCanvasPaint : NSObject <NSCopying>
@property (nonatomic, assign) BOOL hasFill;
@property (nonatomic, assign) BOOL hasStroke;
@property (nonatomic, assign) uint32_t pathFillRule NS_SWIFT_NAME(fillRule);
@property (nonatomic, assign) uint32_t blendMode NS_SWIFT_NAME(blend);
@property (nonatomic, assign) CPDFCanvasColor fillColor NS_SWIFT_NAME(fill);
@property (nonatomic, assign) CPDFCanvasColor strokeColor NS_SWIFT_NAME(stroke);
@property (nonatomic, assign) CPDFCanvasStroke lineStyle NS_SWIFT_NAME(line);
@property (nonatomic, assign) CPDFCanvasMatrix paintTransform NS_SWIFT_NAME(transform);
/// Opaque black fill, no stroke, line width 1, miter limit 10, identity transform. Same as -init.
+ (instancetype)defaultPaint NS_SWIFT_NAME(default());
/// The default paint filled with `fill`.
+ (instancetype)defaultPaintWithFill:(CPDFCanvasColor)fill NS_SWIFT_NAME(default(_:));
@end

/// Text style. `renderMode` is the PDF text render mode (0 fill, 1 stroke, 2 fill+stroke, 3 invisible, 4-7 add to clip).
/// `transform` applies in glyph space before the baseline origin.
@interface CPDFCanvasTextPaint : NSObject <NSCopying>
@property (nonatomic, assign) BOOL hasFill;
@property (nonatomic, assign) BOOL hasStroke;
@property (nonatomic, assign) uint32_t renderMode;
@property (nonatomic, assign) uint32_t blendMode NS_SWIFT_NAME(blend);
@property (nonatomic, assign) CPDFCanvasColor fillColor NS_SWIFT_NAME(fill);
@property (nonatomic, assign) CPDFCanvasColor strokeColor NS_SWIFT_NAME(stroke);
@property (nonatomic, assign) CPDFCanvasStroke lineStyle NS_SWIFT_NAME(line);
@property (nonatomic, assign) CPDFCanvasMatrix paintTransform NS_SWIFT_NAME(transform);
+ (instancetype)defaultPaint NS_SWIFT_NAME(default());
+ (instancetype)defaultPaintWithFill:(CPDFCanvasColor)fill NS_SWIFT_NAME(default(_:));
@end

/// Path style in native device colors. A nil `fill` disables filling, a nil `stroke` disables stroking.
/// Opacities and color components must be finite values in [0, 1].
@interface CPDFCanvasPathPaint : NSObject <NSCopying>
@property (nonatomic, copy, nullable) CPDFCanvasDeviceColor *fillColor NS_SWIFT_NAME(fill);
@property (nonatomic, copy, nullable) CPDFCanvasDeviceColor *strokeColor NS_SWIFT_NAME(stroke);
@property (nonatomic, assign) float fillOpacity;
@property (nonatomic, assign) float strokeOpacity;
@property (nonatomic, assign) CPDFCanvasStroke lineStyle NS_SWIFT_NAME(line);
@property (nonatomic, assign) uint32_t pathFillRule NS_SWIFT_NAME(fillRule);
@property (nonatomic, assign) uint32_t blendMode NS_SWIFT_NAME(blend);
@property (nonatomic, assign) CPDFCanvasMatrix paintTransform NS_SWIFT_NAME(transform);
/// RGB black fill, no stroke, opacities 1, line width 1, miter limit 10, identity transform. Same as -init.
+ (instancetype)defaultPaint NS_SWIFT_NAME(default());
@end

@interface CPDFCanvasGradientStop : NSObject <NSCopying>
@property (nonatomic, assign) float stopOffset NS_SWIFT_NAME(offset);
@property (nonatomic, assign) CPDFCanvasColor stopColor NS_SWIFT_NAME(color);
- (instancetype)initWithOffset:(float)offset color:(CPDFCanvasColor)color NS_SWIFT_NAME(init(offset:color:));
@end

/// `kind`: 0 axial fill, 1 radial fill (both clipped to `path`), 2 axial stroke, 3 radial stroke (along `path`
/// with `stroke`; `blend` must be 0). At least two stops are required.
@interface CPDFCanvasGradient : NSObject <NSCopying>
@property (nonatomic, assign) uint32_t gradientKind NS_SWIFT_NAME(kind);
@property (nonatomic, assign) uint32_t blendMode NS_SWIFT_NAME(blend);
@property (nonatomic, assign) CPDFCanvasPoint p0;
@property (nonatomic, assign) CPDFCanvasPoint p1;
@property (nonatomic, assign) float r0;
@property (nonatomic, assign) float r1;
@property (nonatomic, copy) NSArray<CPDFCanvasGradientStop *> *stops;
@property (nonatomic, copy) NSArray<CPDFCanvasPathSegment *> *path;
@property (nonatomic, assign) CPDFCanvasStroke strokeStyle NS_SWIFT_NAME(stroke);
@property (nonatomic, assign) CPDFCanvasMatrix gradientTransform NS_SWIFT_NAME(transform);
/// Axial fill, line width 1, miter limit 10, identity transform; no stops or path. Same as -init.
+ (instancetype)defaultGradient NS_SWIFT_NAME(default());
@end

/// A positioned glyph. For embedded fonts `glyphId` is the glyph index, for standard fonts the char code.
/// `cluster` is a UTF-8 byte offset into the run's source text.
@interface CPDFCanvasGlyph : NSObject <NSCopying>
@property (nonatomic, assign) uint32_t glyphId NS_SWIFT_NAME(id);
@property (nonatomic, assign) float xAdvance;
@property (nonatomic, assign) float yAdvance;
@property (nonatomic, assign) float xOffset;
@property (nonatomic, assign) float yOffset;
@property (nonatomic, assign) uint32_t cluster;
- (instancetype)initWithId:(uint32_t)glyphId xAdvance:(float)xAdvance cluster:(uint32_t)cluster NS_SWIFT_NAME(init(id:xAdvance:cluster:));
@end

@class CPDFCanvasFont;

@interface CPDFCanvasGlyphRun : NSObject <NSCopying>
@property (nonatomic, strong, nullable) CPDFCanvasFont *font;
@property (nonatomic, assign) float fontSize NS_SWIFT_NAME(size);
@property (nonatomic, assign) float charSpace;
@property (nonatomic, assign) CPDFCanvasPoint runOrigin NS_SWIFT_NAME(origin);
@property (nonatomic, copy) NSArray<CPDFCanvasGlyph *> *glyphs;
@property (nonatomic, copy, nullable) NSString *sourceText;
@end

/// `format`: 0 PNG, 1 JPEG, 2 tightly packed RGBA8 (`width`/`height` required), 3 JPEG 2000 (JP2 or J2K),
/// 4 JBIG2 (size required, optional `jbig2Globals`), 5 CCITT (size, `ccittK`, `blackIs1`, `encodedByteAlign`).
@interface CPDFCanvasImageDesc : NSObject <NSCopying>
@property (nonatomic, assign) uint32_t imageFormat NS_SWIFT_NAME(format);
@property (nonatomic, assign) int32_t pixelWidth NS_SWIFT_NAME(width);
@property (nonatomic, assign) int32_t pixelHeight NS_SWIFT_NAME(height);
@property (nonatomic, assign) int32_t ccittK;
@property (nonatomic, assign) BOOL blackIs1;
@property (nonatomic, assign) BOOL encodedByteAlign;
@property (nonatomic, copy, nullable) NSData *jbig2Globals;
- (instancetype)initWithImageFormat:(uint32_t)format NS_SWIFT_NAME(init(format:));
@end

/// A link annotation. `target` is the URI, file, script or named action; `destinationName` a named destination
/// for GoTo. Without a name, GoTo/GoToRemote use `pageIndex` (0-based), `fit` (0 XYZ ... 7 FitBV), `destination`
/// and `zoom`. `flags` is the annotation /F value. Setting `linkColor` turns on `hasColor`.
@interface CPDFCanvasLink : NSObject <NSCopying>
@property (nonatomic, assign) CPDFCanvasBox linkArea NS_SWIFT_NAME(area);
@property (nonatomic, assign) CPDFCanvasLinkAction linkAction NS_SWIFT_NAME(action);
@property (nonatomic, assign) uint32_t fitMode NS_SWIFT_NAME(fit);
@property (nonatomic, assign) BOOL newWindow;
@property (nonatomic, assign) CPDFCanvasLinkHighlight highlightMode NS_SWIFT_NAME(highlight);
@property (nonatomic, copy, nullable) NSString *target;
@property (nonatomic, copy, nullable) NSString *destinationName;
@property (nonatomic, assign) int32_t destinationPageIndex NS_SWIFT_NAME(pageIndex);
@property (nonatomic, assign) CPDFCanvasBox destinationBox NS_SWIFT_NAME(destination);
@property (nonatomic, assign) float zoomFactor NS_SWIFT_NAME(zoom);
@property (nonatomic, assign) float linkBorderWidth NS_SWIFT_NAME(borderWidth);
/// Up to 8 dash lengths in points.
@property (nonatomic, copy, nullable) NSArray<NSNumber *> *dash;
@property (nonatomic, assign) BOOL hasColor;
@property (nonatomic, assign) CPDFCanvasColor linkColor NS_SWIFT_NAME(color);
@property (nonatomic, assign) uint32_t annotationFlags NS_SWIFT_NAME(flags);
@end

/// Standard document information. nil fields are passed to the Core as empty strings.
@interface CPDFCanvasDocumentInfo : NSObject <NSCopying>
@property (nonatomic, copy, nullable) NSString *title;
@property (nonatomic, copy, nullable) NSString *author;
@property (nonatomic, copy, nullable) NSString *subject;
@property (nonatomic, copy, nullable) NSString *keywords;
@property (nonatomic, copy, nullable) NSString *creator;
@property (nonatomic, copy, nullable) NSString *producer;
@end

#pragma mark - Path builder

/// Builds reusable geometry without touching any canvas. Every builder method returns the builder for chaining.
/// A rejected call (non-finite coordinates, invalid box or radius, LineTo/CubicTo/Close without an open subpath)
/// leaves the existing segments unchanged, marks the builder `failed` and is reported through
/// +[CPDFCanvasDocument lastError]; drawing a failed builder fails.
@interface CPDFCanvasPathBuilder : NSObject <NSCopying>
@property (nonatomic, readonly) NSUInteger segmentCount NS_SWIFT_NAME(count);
/// YES after any rejected builder call since creation or the last -clearPath.
@property (nonatomic, readonly) BOOL failed;
- (instancetype)clearPath NS_SWIFT_NAME(clear());
- (NSArray<CPDFCanvasPathSegment *> *)toSegments;

- (instancetype)moveTo:(CPDFCanvasPoint)point NS_SWIFT_NAME(moveTo(_:));
- (instancetype)moveToX:(float)x y:(float)y NS_SWIFT_NAME(moveTo(_:_:));
- (instancetype)lineTo:(CPDFCanvasPoint)point NS_SWIFT_NAME(lineTo(_:));
- (instancetype)lineToX:(float)x y:(float)y NS_SWIFT_NAME(lineTo(_:_:));
- (instancetype)cubicTo:(CPDFCanvasPoint)control1 control2:(CPDFCanvasPoint)control2 end:(CPDFCanvasPoint)end NS_SWIFT_NAME(cubicTo(_:_:_:));
- (instancetype)cubicToX1:(float)x1 y1:(float)y1 x2:(float)x2 y2:(float)y2 x3:(float)x3 y3:(float)y3 NS_SWIFT_NAME(cubicTo(_:_:_:_:_:_:));
- (instancetype)closePath NS_SWIFT_NAME(close());
- (instancetype)addRect:(CPDFCanvasBox)box NS_SWIFT_NAME(addRect(_:));
- (instancetype)addRectLeft:(float)left bottom:(float)bottom right:(float)right top:(float)top NS_SWIFT_NAME(addRect(_:_:_:_:));
/// Equal corner radii, reduced to fit the box; 0 is a rectangle.
- (instancetype)addRoundRect:(CPDFCanvasBox)box radius:(float)radius NS_SWIFT_NAME(addRoundRect(_:_:));
- (instancetype)addCircle:(CPDFCanvasPoint)center radius:(float)radius NS_SWIFT_NAME(addCircle(_:_:));
- (instancetype)addCircleX:(float)x y:(float)y radius:(float)radius NS_SWIFT_NAME(addCircle(_:_:_:));
- (instancetype)addEllipse:(CPDFCanvasBox)box NS_SWIFT_NAME(addEllipse(_:));
/// An open arc of the ellipse inscribed in `box`. 0 degrees points to +X; positive sweeps turn counterclockwise;
/// 0 < |sweep| <= 360. The default connection is MoveTo.
- (instancetype)addArc:(CPDFCanvasBox)box startDegrees:(float)start sweepDegrees:(float)sweep NS_SWIFT_NAME(addArc(_:_:_:));
- (instancetype)addArc:(CPDFCanvasBox)box startDegrees:(float)start sweepDegrees:(float)sweep connection:(CPDFCanvasArcConnection)connection NS_SWIFT_NAME(addArc(_:_:_:_:));
@end

NS_ASSUME_NONNULL_END
