//
//  CPDFLaunchAction.h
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
 * CPDFLaunchAction, a subclass of CPDFAction, defines methods for getting and setting the file of a launch action.
 *
 * @discussion A CPDFLaunchAction object represents a launch action (/S /Launch, file specification in /F) that opens a file or launches an application.
 */
@interface CPDFLaunchAction : CPDFAction

#pragma mark - Initializers

/**
 * Initializes a launch action with the specified file path.
 *
 * @param filePath The path of the file to open or the application to launch.
 */
- (instancetype)initWithFilePath:(NSString *)filePath NS_DESIGNATED_INITIALIZER;

#pragma mark - Accessors

/**
 * The path of the file to open or the application to launch.
 */
@property (nonatomic,copy) NSString *filePath;

@end
