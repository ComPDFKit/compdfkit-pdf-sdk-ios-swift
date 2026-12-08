//
//  CPDFImportDataAction.h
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
 * CPDFImportDataAction, a subclass of CPDFAction, defines methods for getting and setting the file of an import-data action.
 *
 * @discussion A CPDFImportDataAction object represents an import-data action (/S /ImportData, file specification in /F) that imports field values from an FDF file.
 */
@interface CPDFImportDataAction : CPDFAction

#pragma mark - Initializers

/**
 * Initializes an import-data action with the specified file path.
 *
 * @param filePath The path of the FDF file to import field values from.
 */
- (instancetype)initWithFilePath:(NSString *)filePath NS_DESIGNATED_INITIALIZER;

#pragma mark - Accessors

/**
 * The path of the FDF file to import field values from.
 */
@property (nonatomic,copy) NSString *filePath;

@end
