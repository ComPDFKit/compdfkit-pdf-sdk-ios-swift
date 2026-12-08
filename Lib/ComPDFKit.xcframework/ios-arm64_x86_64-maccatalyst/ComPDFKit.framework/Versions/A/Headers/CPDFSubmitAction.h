//
//  CPDFSubmitAction.h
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
 * CPDFSubmitAction, a subclass of CPDFAction, defines methods for getting and setting the target URL, fields and flags of a submit-form action.
 *
 * @discussion A CPDFSubmitAction object represents a submit-form action (/S /SubmitForm, URL in /F, field names in /Fields, flags in /Flags).
 */
@interface CPDFSubmitAction : CPDFAction 

#pragma mark - Initializers

/**
 * Initializes a submit-form action with the specified URL.
 *
 * @param url The URL to submit the form data to.
 */
- (instancetype)initWithURL:(NSString *)url;

/**
 * Initializes a submit-form action.
 *
 * @param url The URL to submit the form data to.
 * @param fields The fully qualified names of the fields to include or exclude; nil or empty means all fields.
 * @param flags The submit-form flags (PDF specification Table 237, e.g. 1 = Include/Exclude, 4 = ExportFormat).
 */
- (instancetype)initWithURL:(NSString *)url fields:(NSArray<NSString *> *)fields flags:(NSUInteger)flags;

#pragma mark - Accessors

/**
 * Returns the URL the form data is submitted to.
 */
- (NSString *)url;

/**
 * The fully qualified names of the fields to include or exclude (see flags); empty means all fields.
 */
@property (nonatomic,copy) NSArray<NSString *> *fields;

/**
 * The submit-form flags (/Flags).
 */
@property (nonatomic,assign) NSUInteger flags;

@end
