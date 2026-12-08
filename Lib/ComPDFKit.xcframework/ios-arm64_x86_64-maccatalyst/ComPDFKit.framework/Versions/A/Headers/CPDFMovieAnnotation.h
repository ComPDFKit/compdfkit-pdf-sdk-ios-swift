//
//  CPDFMovieAnnotation.h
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

/**
 * A CPDFMovieAnnotation object contains animated graphics and sound to be presented on the computer screen and through the speakers.
 */
@interface CPDFMovieAnnotation : CPDFAnnotation

- (NSString *)mediaPath;

/**
 * Returns the URL of the media when it refers to an external (online) source instead of embedded data.
 *
 * @discussion Returns nil when the media is embedded (use mediaPath instead) or has no URL.
 */
- (NSString *)mediaURL;

@end
