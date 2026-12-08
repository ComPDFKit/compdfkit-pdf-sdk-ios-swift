//
//  CPDFTextWidgetAnnotation.h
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
 * A CPDFTextWidgetAnnotation object allows you to manage the appearance and content of text fields.
 *
 * @discussion CPDFTextWidgetAnnotation inherits general annotation behavior from the CPDFWidgetAnnotation class.
 */
@interface CPDFTextWidgetAnnotation : CPDFWidgetAnnotation

/**
 * String value associated with text field.
 */
@property (nonatomic,strong) NSString *stringValue;

/**
 * Maximum text length, counted in user-perceived characters (composed character sequences).
 * A value of 0 removes the limit. Negative values are ignored. Applies only to text fields.
 * Comb fields use this value as their cell count.
 *
 * Text longer than the limit is truncated: setting a longer stringValue keeps only the first
 * maxLength characters, and lowering maxLength below the length of the current value truncates
 * that value. A value already stored in a document is left as-is until it is changed.
 */
@property (nonatomic,assign) NSInteger maxLength;

/**
 * Alignment of text. Supported: NSLeftTextAlignment, NSRightTextAlignment and NSCenterTextAlignment.
 *
 * @discussion Same value as CPDFWidgetAnnotation.textAlignment (/Q).
 */
@property (nonatomic,assign) NSTextAlignment alignment;

/**
 * Configuring multiline PDF text fields.
 */
@property (nonatomic,assign) BOOL isMultiline;

/**
 * Method to get / set whether the text field is marked as a date field.
 *
 * @discussion Setting only writes the ComPDFKit date marker; it does not add date format or keystroke actions, so other
 *             viewers do not treat the field as a date field. Use -setDateFieldWithFormat: for that; it also sets this
 *             property to YES.
 */
@property (nonatomic,assign) BOOL isDate;

/**
 * Method to get / set the default value of the text field (/DV), used when the form is reset.
 *
 * @discussion Setting the default value does not change the current value (stringValue).
 */
@property (nonatomic,strong) NSString *defaultValue;

/**
 * Method to get / set whether the text field is a password field (field flag Password).
 *
 * @discussion A password field displays its value as bullets.
 */
@property (nonatomic,assign) BOOL isPassword;

/**
 * Method to get / set whether the text field is a comb field (field flag Comb): the field is divided into
 * maxLength equally spaced cells, one character per cell.
 *
 * @discussion The comb flag only takes effect when maxLength is greater than 0 and the field is not multiline;
 *             the getter returns YES only in that case.
 */
@property (nonatomic,assign) BOOL isComb;

/**
 * Makes the text field a date field with the given Acrobat-style date format (for example @"yyyy-mm-dd" or
 * @"dd/mm/yyyy").
 *
 * @discussion Writes the field's Format and Keystroke JavaScript actions (/AA /F and /AA /K, AFDate_FormatEx and
 *             AFDate_KeystrokeEx) and sets isDate to YES. Passing nil or an empty string uses @"yyyy-mm-dd".
 *             To create a date field, create a text field as usual (-initWithPage:document: followed by
 *             -[CPDFPage updateAndAddAnnotation:]) and call this method.
 *
 * @return YES if the field was made a date field.
 */
- (BOOL)setDateFieldWithFormat:(NSString *)format;

/**
 * Method to get / set the date format of a date field, or an empty string if the field is not a date field.
 *
 * @discussion The format is read from the field's AFDate_* Format / Keystroke JavaScript. Setting rewrites these
 *             actions with the new format; nil or an empty string is ignored. Use -setDateFieldWithFormat: to turn a
 *             text field into a date field.
 */
@property (nonatomic,strong) NSString *dateFormat;

/**
 * Method to get / set whether the text field is not spell checked (field flag DoNotSpellCheck).
 */
@property (nonatomic,assign) BOOL doNotSpellCheck;

/**
 * Method to get / set whether the text field holds the path of a file to submit with the form (field flag FileSelect).
 */
@property (nonatomic,assign) BOOL isFileSelect;

/**
 * Method to get / set whether the text field is a rich text field (field flag RichText).
 */
@property (nonatomic,assign) BOOL isRichTextEnabled;

/**
 * Method to get / set the rich text value of the text field (/RV): an XHTML string (<body> element), or an empty string.
 *
 * @discussion Setting a rich text value also sets isRichTextEnabled. The plain text value (/V) is not changed; set
 *             stringValue as well to keep both in sync for viewers without rich text support.
 */
@property (nonatomic,strong) NSString *richText;

/**
 * Method to get / set the default rich text value of the text field, or an empty string.
 *
 * @discussion Stored in the field's default value (/DV), the same entry as defaultValue. Setting a default rich text
 *             value also sets isRichTextEnabled.
 */
@property (nonatomic,strong) NSString *defaultRichText;

/**
 * Sets the field value and reports whether the core accepted it.
 *
 * @discussion -setStringValue: ignores the outcome. The core refuses a value, for example, when the
 * field's format or validation rejects it; the cached stringValue is then left unchanged. The core
 * gives no reason for a refusal.
 *
 * @return YES if the value was written.
 */
- (BOOL)applyStringValue:(NSString *)value;

/**
 * Whether the text field has the comb flag set (one character per cell, the cell count being maxLength).
 *
 * @discussion Reads and writes the raw PDF Comb flag; unlike isComb, the getter does not check maxLength or multiline.
 * Comb needs maxLength > 0 and a single-line field to take effect, and setting it does not change either.
 * Setting it rebuilds the appearance.
 */
@property (nonatomic,assign) BOOL isCombField;

/**
 * Whether the field holds rich text (PDF RichText flag). Same flag as isRichTextEnabled.
 *
 * @discussion Setting it only writes the flag; it does not create the rich text value (see richText).
 */
@property (nonatomic,assign) BOOL isRichText;

@end
