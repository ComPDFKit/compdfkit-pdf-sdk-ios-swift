//
//  CPDFResetFormAction.h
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
 * CPDFResetFormAction, a subclass of CPDFAction, defines methods for getting and clearing fields in a PDF form.
 *
 * @discussion A CPDFResetFormAction object represents an action associated with a PDF form.
 */
@interface CPDFResetFormAction : CPDFAction

#pragma mark - Initializers

/**
 * Initializes a reset-form action.
 *
 * @param fields The fully qualified names of the fields to reset or keep (see flags); nil or empty means all fields.
 * @param flags The reset-form flags (PDF specification Table 239, 1 = Include/Exclude).
 */
- (instancetype)initWithFields:(NSArray<NSString *> *)fields flags:(NSUInteger)flags;

#pragma mark - Accessors

/**
 * The fully qualified names of the fields to reset or keep (see flags); empty means all fields.
 */
@property (nonatomic,copy) NSArray<NSString *> *fields;

/**
 * The reset-form flags (/Flags).
 */
@property (nonatomic,assign) NSUInteger flags;

@end
