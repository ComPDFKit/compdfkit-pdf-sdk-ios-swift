//
//  CPDFAction.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import <ComPDFKit/CPDFKitPlatform.h>

/**
 * An action that is performed when, for example, a PDF annotation is activated or an outline item is clicked.
 *
 * @discussion A CPDFAction object represents an action associated with a PDF element, such as an annotation or a link, that the viewer application can perform. See the Adobe PDF Specification for more about actions and action types.
 * CPDFAction is an abstract superclass of the following concrete classes: CPDFGoToAction, CPDFURLAction, CPDFNamedAction, CPDFResetFormAction, CPDFSubmitAction, CPDFJavaScriptAction, CPDFHideAction, CPDFLaunchAction, CPDFImportDataAction.
 */
@interface CPDFAction : NSObject

/**
 * Returns the type of the action.
 *
 * @discussion Type based on the Adobe PDF Specification (1.7), Table 8.48: Action types.
 */
@property (nonatomic,readonly) NSInteger type;

/**
 * The actions performed after this action (the /Next entry), in execution order.
 *
 * @discussion The getter returns standalone copies of the chained actions; modifying a returned action does not change the receiver, set the array again instead.
 * The setter replaces the whole chain with copies of the given actions; pass nil or an empty array to remove it. Set the chain before attaching the action to an annotation, widget or outline item.
 * A go-to action in the chain resolves its destination only when the receiver itself is a CPDFGoToAction read from a document.
 * Returns an empty array when the action has no chained actions.
 */
@property (nonatomic,copy) NSArray<CPDFAction *> *nextActions;

/**
 * Returns the JavaScript source of the action.
 *
 * @discussion Only meaningful for JavaScript actions (type 14); returns nil for other action types or when the action has no script.
 * ComPDFKit does not execute the script. To change the script, use CPDFJavaScriptAction.
 */
@property (nonatomic,readonly,copy,nullable) NSString *javaScript;

/**
 * Returns the names of the form fields affected by the action.
 *
 * @discussion Meaningful for SubmitForm (type 11), ResetForm (type 12) and Hide (type 9) actions. For SubmitForm / ResetForm an empty array means the action applies to all fields
 * (or, when the action's IncludeExclude flag is set, to all fields except none); for Hide it returns the target field names. Returns an empty array for other action types.
 */
@property (nonatomic,readonly,copy,nonnull) NSArray<NSString *> *fieldNames;

/**
 * Returns the hide state of a Hide action (the /H entry).
 *
 * @discussion YES hides the target annotations, NO shows them. Only meaningful for Hide actions (type 9); returns NO for other action types.
 * Same value as CPDFHideAction.hide.
 */
@property (nonatomic,readonly) BOOL hideStatus;

@end
