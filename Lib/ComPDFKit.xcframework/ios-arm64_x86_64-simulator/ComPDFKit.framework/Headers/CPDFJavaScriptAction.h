//
//  CPDFJavaScriptAction.h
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
 * CPDFJavaScriptAction, a subclass of CPDFAction, defines methods for getting and setting the script of a JavaScript action.
 *
 * @discussion A CPDFJavaScriptAction object represents a JavaScript action (/S /JavaScript, script in /JS).
 */
@interface CPDFJavaScriptAction : CPDFAction

#pragma mark - Initializers

/**
 * Initializes a JavaScript action with the specified script.
 *
 * @param javaScript The JavaScript source to execute.
 */
- (instancetype)initWithJavaScript:(NSString *)javaScript NS_DESIGNATED_INITIALIZER;

#pragma mark - Accessors

/**
 * The JavaScript source of the action.
 */
@property (nonatomic,copy) NSString *javaScript;

@end
