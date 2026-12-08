//
//  CPDFQRCodeWidgetAnnotation.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import <ComPDFKit/CPDFWidgetAnnotation.h>

/**
 * QR code error correction level.
 */
typedef NS_ENUM(NSInteger, CPDFQRCodeErrorCorrectionLevel) {
    /** Recovers about 7% of the symbol. */
    CPDFQRCodeErrorCorrectionLevelL = 0,
    /** Recovers about 15% of the symbol. */
    CPDFQRCodeErrorCorrectionLevelM = 1,
    /** Recovers about 25% of the symbol. */
    CPDFQRCodeErrorCorrectionLevelQ = 2,
    /** Recovers about 30% of the symbol. */
    CPDFQRCodeErrorCorrectionLevelH = 3
};

/**
 * A CPDFQRCodeWidgetAnnotation object is a form field whose appearance is a QR code generated from its content.
 *
 * @discussion CPDFQRCodeWidgetAnnotation inherits general annotation behavior from the CPDFWidgetAnnotation class.
 *
 * @note Use @c -initWithPage:document: to create a QR code widget, set its bounds and content,
 *       then call @c -[CPDFPage updateAndAddAnnotation:] to attach it.
 *       Changing the content, error correction level or quiet zone regenerates the appearance.
 */
@interface CPDFQRCodeWidgetAnnotation : CPDFWidgetAnnotation

/**
 * Method to get / set the content encoded in the QR code.
 *
 * @discussion Any Unicode text is accepted; it is stored as UTF-8. Empty strings (and nil) are rejected and
 *             leave the current content unchanged.
 */
@property (nonatomic,copy) NSString *content;

/**
 * Method to get / set the error correction level of the QR code.
 */
@property (nonatomic,assign) CPDFQRCodeErrorCorrectionLevel errorCorrectionLevel;

/**
 * Method to get / set the width of the white margin around the QR code, measured in QR modules.
 *
 * @discussion Valid range is 4-64; the default is 4. Values outside the range are rejected and leave the
 *             current value unchanged.
 */
@property (nonatomic,assign) NSInteger quietZoneModules;

@end
