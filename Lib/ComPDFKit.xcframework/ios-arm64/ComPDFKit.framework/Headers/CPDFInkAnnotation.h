//
//  CPDFInkAnnotation.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import <ComPDFKit/CPDFAnnotation.h>
#import <ComPDFKit/CPDFMeasureInfo.h>

#if TARGET_OS_IPHONE
/**
 * Measurement properties of an arc measurement (CPDFMeasureTypeArc) on an ink annotation.
 *
 * @discussion captionType selects the value shown in the measurement label: CPDFCaptionTypeArcLength (default),
 * CPDFCaptionTypeRadius, CPDFCaptionTypeDiameter or CPDFCaptionTypeAngle (central angle in degrees). Other values
 * fall back to the arc length.
 */
@interface CPDFArcMeasureInfo : CPDFMeasureInfo

/**
 *  Getting the measure type in the measurement property value
 */
@property (nonatomic,assign,readonly) CPDFMeasureType mesureType;

@end
#endif

/**
 * A CPDFInkAnnotation object displays one or more disjoint paths on a page. This is typically used to represent a freehand jotting or “scribble” of handwritten text.
 *
 * @discussion The setBorderWidth: method of the CPDFAnnotation class determines the stroke thickness.
 * The setColor: method of the CPDFAnnotation class determines the stroke color.
 */
@interface CPDFInkAnnotation : CPDFAnnotation

// null_unspecified keeps the existing Swift import (implicitly unwrapped) and satisfies
// -Wnullability-completeness, which the nullable arc measurement APIs below turn on for this file.
/**
 * Method to get / set an array containing the points that make up an annotation.
 */
@property (nonatomic,strong,null_unspecified) NSArray<NSArray *> *paths;

#if TARGET_OS_IPHONE
#pragma mark - Arc measurement

/**
 * Method to determine whether the annotation carries a measurement (an arc measurement for ink annotations).
 */
@property (nonatomic,assign,readonly) BOOL isMeasure;

/**
 * Sets the three points that define the measured circular arc, in page coordinates.
 *
 * @param startPoint The start of the arc.
 * @param controlPoint A point on the arc between the start and the end.
 * @param endPoint The end of the arc.
 * @return NO when a point is not finite or the three points are (nearly) collinear; the previous arc is then kept.
 *
 * @discussion Pass the points clockwise: start, control, end. When the annotation already carries an arc measurement
 * the arc, the ink path and the measurement result are updated at once; otherwise the points are used by the next
 * measureInfo assignment. Applying the arc replaces the ink paths with the arc curve.
 */
- (BOOL)setArcStartPoint:(CGPoint)startPoint controlPoint:(CGPoint)controlPoint endPoint:(CGPoint)endPoint NS_SWIFT_NAME(setArcPoints(start:control:end:));

/**
 * The three arc points (start, control, end) last set with -setArcStartPoint:controlPoint:endPoint:, as CGPoint NSValues.
 *
 * @discussion Nil when no arc points were set on this object. The core library does not expose the stored arc points,
 * so an arc measurement read from a document returns nil here although its measurement result is available.
 */
@property (nonatomic,readonly,copy,nullable) NSArray<NSValue *> *arcPoints;

/**
 * Method to get / set the arc measure info of the annotation after added to page.
 *
 * @discussion Setting it turns the annotation into an arc measurement (CPDFMeasureTypeArc): the arc defined by
 * -setArcStartPoint:controlPoint:endPoint: is written as the ink path and the result is stored with the annotation.
 * Arc points are required unless the annotation already carries an arc measurement read from a document.
 * Setting nil is ignored. The setting takes effect only after the annotation is added to a page.
 * After a successful update formatValue holds the label text; read raw values with
 * -measurementResultWithCaptionType: (CPDFCaptionTypeArcLength, CPDFCaptionTypeRadius, CPDFCaptionTypeDiameter,
 * CPDFCaptionTypeAngle).
 */
@property (nonatomic,strong,nullable) CPDFArcMeasureInfo *measureInfo;

/**
 * Releases the loaded arc measurement object without removing measurement data from the annotation.
 *
 * @discussion The annotation remains measured. Its arc points, measurement info, ink path, and appearance are unchanged.
 * The measurement can be loaded again when reading a result. Calling this on unmeasured ink has no effect.
 */
- (void)removeMeasure;
#endif

@end
