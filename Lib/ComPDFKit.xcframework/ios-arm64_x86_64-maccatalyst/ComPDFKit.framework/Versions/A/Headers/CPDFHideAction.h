//
//  CPDFHideAction.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import <ComPDFKit/CPDFAction.h>

/**
 * CPDFHideAction, a subclass of CPDFAction, defines methods for getting and setting the fields hidden or shown by a hide action.
 *
 * @discussion A CPDFHideAction object represents a hide action (/S /Hide, fully qualified field names in /T, hide flag in /H).
 */
@interface CPDFHideAction : CPDFAction

#pragma mark - Initializers

/**
 * Initializes a hide action.
 *
 * @param fieldNames The fully qualified names of the form fields to hide or show.
 * @param hide YES to hide the fields, NO to show them.
 */
- (instancetype)initWithFieldNames:(NSArray<NSString *> *)fieldNames hide:(BOOL)hide NS_DESIGNATED_INITIALIZER;

#pragma mark - Accessors

/**
 * The fully qualified names of the form fields affected by the action.
 *
 * @discussion Targets given as annotation dictionaries instead of field names are not listed.
 */
@property (nonatomic,copy) NSArray<NSString *> *fieldNames;

/**
 * Whether the action hides (YES) or shows (NO) the fields. The default is YES.
 */
@property (nonatomic,assign) BOOL hide;

@end
