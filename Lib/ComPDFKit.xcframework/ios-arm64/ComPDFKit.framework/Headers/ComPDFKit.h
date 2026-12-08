//
//  ComPDFKit.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import <ComPDFKit/CPDFKit.h>
#import <ComPDFKit/CPDFKitPlatform.h>
#import <ComPDFKit/CPDFKitConfig.h>

#import <ComPDFKit/CPDFDocument.h>
#import <ComPDFKit/CPDFLayer.h>
#import <ComPDFKit/CPDFOptimizeOption.h>
#import <ComPDFKit/CPDFBookmark.h>
#import <ComPDFKit/CPDFOutline.h>
#import <ComPDFKit/CPDFWatermark.h>
#import <ComPDFKit/CPDFHeaderFooter.h>
#import <ComPDFKit/CPDFBates.h>
#import <ComPDFKit/CPDFBackground.h>
#import <ComPDFKit/CPDFSignature.h>
#import <ComPDFKit/CPDFDeferredSignSession.h>
#import <ComPDFKit/CPDFTSAClient.h>
#import <ComPDFKit/CPDFTimestamp.h>
#import <ComPDFKit/CPDFCertificateService.h>
#import <ComPDFKit/CPDFLtvService.h>
#import <ComPDFKit/CPDFDestination.h>
#import <ComPDFKit/CPDFUtilities.h>

#import <ComPDFKit/CPDFAction.h>
#import <ComPDFKit/CPDFGoToAction.h>
#import <ComPDFKit/CPDFURLAction.h>
#import <ComPDFKit/CPDFNamedAction.h>
#import <ComPDFKit/CPDFResetFormAction.h>
#import <ComPDFKit/CPDFSubmitAction.h>
#import <ComPDFKit/CPDFJavaScriptAction.h>
#import <ComPDFKit/CPDFHideAction.h>
#import <ComPDFKit/CPDFLaunchAction.h>
#import <ComPDFKit/CPDFImportDataAction.h>

#import <ComPDFKit/CPDFPage.h>
#import <ComPDFKit/CPDFProgressiveRenderSession.h>
#import <ComPDFKit/CPDFSelection.h>

#import <ComPDFKit/CPDFBorder.h>
#import <ComPDFKit/CPDFAnnotation.h>
#import <ComPDFKit/CPDFTextAnnotation.h>
#import <ComPDFKit/CPDFLinkAnnotation.h>
#import <ComPDFKit/CPDFFreeTextAnnotation.h>
#import <ComPDFKit/CPDFLineAnnotation.h>
#import <ComPDFKit/CPDFSquareAnnotation.h>
#import <ComPDFKit/CPDFCircleAnnotation.h>
#import <ComPDFKit/CPDFMarkupAnnotation.h>
#import <ComPDFKit/CPDFStampAnnotation.h>
#import <ComPDFKit/CPDFInkAnnotation.h>
#import <ComPDFKit/CPDFSoundAnnotation.h>
#import <ComPDFKit/CPDFAttachmentAnnotation.h>
#import <ComPDFKit/CPDFAttachment.h>
#import <ComPDFKit/CPDFMovieAnnotation.h>
#import <ComPDFKit/CPDFSignatureAnnotation.h>
#import <ComPDFKit/CPDFRedactAnnotation.h>
#import <ComPDFKit/CPDFDistanceMeasureInfo.h>
#import <ComPDFKit/CPDFPolylineAnnotation.h>
#import <ComPDFKit/CPDFPolygonAnnotation.h>
#import <ComPDFKit/CPDFPerimeterMeasureInfo.h>
#import <ComPDFKit/CPDFAreaMeasureInfo.h>
#import <ComPDFKit/CPDFAngleMeasureInfo.h>
#import <ComPDFKit/CPDFCountMeasureInfo.h>
#import <ComPDFKit/CPDFBorderEffect.h>
#import <ComPDFKit/CPDFSquareAreaStyle.h>

#import <ComPDFKit/CPDFWidgetAnnotation.h>
#import <ComPDFKit/CPDFButtonWidgetAnnotation.h>
#import <ComPDFKit/CPDFChoiceWidgetAnnotation.h>
#import <ComPDFKit/CPDFTextWidgetAnnotation.h>
#import <ComPDFKit/CPDFSignatureWidgetAnnotation.h>
#import <ComPDFKit/CPDFQRCodeWidgetAnnotation.h>
#import <ComPDFKit/CPDFSignatureValidation.h>
#import <ComPDFKit/CPDFSignExternal.h>
#import <ComPDFKit/CPDFSignatureWorkflow.h>
#import <ComPDFKit/CPDFPadesSigner.h>
#import <ComPDFKit/CPDFAnnotation+Utilities.h>

#import <ComPDFKit/CPDFView.h>
#import <ComPDFKit/CPDFView+Editing.h>
#import <ComPDFKit/CPDFCompareOverlay.h>
#import <ComPDFKit/CPDFCompareContent.h>
#import <ComPDFKit/CPDFCompareResults.h>

#import <ComPDFKit/CPDFDocumentMemoryDistribution.h>
#import <ComPDFKit/CPDFFont.h>
