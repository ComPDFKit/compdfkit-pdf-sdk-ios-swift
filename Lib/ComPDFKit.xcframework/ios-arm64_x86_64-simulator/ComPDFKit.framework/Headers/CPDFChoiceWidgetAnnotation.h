//
//  CPDFChoiceWidgetAnnotation.h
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

@interface CPDFChoiceWidgetItem : NSObject

@property (nonatomic,strong) NSString *value;
@property (nonatomic,strong) NSString *string;

@end

/**
 * A CPDFChoiceWidgetAnnotation object provides user interactivity on a page of a PDF document, in the form of pop-up menus and lists.
 *
 * @discussion CPDFButtonWidgetAnnotation inherits general annotation behavior from the CPDFWidgetAnnotation class.
 *
 * @note Migration from previous versions:
 *       Use @c -initWithPage:document:listChoice: to create choice widget annotations,
 *       then call @c -[CPDFPage updateAndAddAnnotation:] to attach them.
 */
@interface CPDFChoiceWidgetAnnotation : CPDFWidgetAnnotation

/**
 * Initializes a choice widget annotation with page, document and list choice flag.
 *
 * @param page         The page on which the annotation will reside.
 * @param document     The document that owns the page.
 * @param isListChoice YES to create a list-box; NO for a combo-box.
 *
 * @discussion Creates the engine object and binds it to the page.
 *             Call @c -[CPDFPage updateAndAddAnnotation:] to finish registration.
 */
- (nullable instancetype)initWithPage:(CPDFPage *)page document:(CPDFDocument *)document listChoice:(BOOL)isListChoice;

/**
 * Returns a Boolean value indicating whether the widget annotation is a list.
 *
 * @discussion There are two flavors of Choice widget annotations, lists and pop-up menus. These methods allow you to differentiate.
 */
@property (nonatomic,readonly) BOOL isListChoice;

/**
 * Returns an array of CPDFChoiceWidgetItem that represent the items available in the list or pop-up menu of the choice widget annotation.
 */
@property (nonatomic,strong) NSArray<CPDFChoiceWidgetItem *> *items;

@property (nonatomic,assign) NSInteger selectItemAtIndex;

/**
 * Method to get / set the default value of the field (/DV), used when the form is reset.
 *
 * @discussion Typically used for combo boxes and single-selection list boxes. The value is an item's export value.
 *             Setting the default value does not change the current selection.
 */
@property (nonatomic,strong) NSString *defaultValue;

/**
 * Method to get / set the default values of the field (/DV as an array), used by multiple-selection list boxes.
 *
 * @discussion Setting the default values does not change the current selection.
 */
@property (nonatomic,strong) NSArray<NSString *> *defaultValues;

/**
 * Method to get / set the index of the default item, or -1 if there is none.
 *
 * @discussion Setting the default item does not change the current selection. Negative values are ignored.
 */
@property (nonatomic,assign) NSInteger defaultSelectedIndex;

/**
 * Method to get / set the indexes of the default items (multiple-selection list boxes).
 *
 * @discussion Setting the default items does not change the current selection.
 */
@property (nonatomic,strong) NSIndexSet *defaultSelectedIndexes;

/**
 * Method to get / set whether more than one item of a list box can be selected (field flag MultiSelect).
 *
 * @discussion Applies to list boxes only; combo boxes return NO and setting is ignored.
 */
@property (nonatomic,assign) BOOL allowsMultipleSelection;

/**
 * Method to get / set whether the items are sorted alphabetically by PDF editors (field flag Sort).
 *
 * @discussion The flag is a hint for editing applications; setting it does not reorder items.
 */
@property (nonatomic,assign) BOOL isSorted;

/**
 * Method to get / set whether the text typed in an editable combo box is not spell checked (field flag DoNotSpellCheck).
 */
@property (nonatomic,assign) BOOL doNotSpellCheck;

/**
 * Replaces the export value and display string of the item at the given index.
 *
 * @discussion The other items and their order are kept. A nil value or string is written as an empty string.
 *
 * @return YES if the item was updated.
 */
- (BOOL)updateItemAtIndex:(NSInteger)index withItem:(CPDFChoiceWidgetItem *)item;

/**
 * Moves the item at fromIndex to toIndex; the items in between shift by one position.
 *
 * @return YES if the item was moved.
 */
- (BOOL)moveItemFromIndex:(NSInteger)fromIndex toIndex:(NSInteger)toIndex;

/**
 * Whether a viewer should present the items sorted (PDF Sort flag). Setting it only writes the flag;
 * it does not reorder `items`. Same field flag as isSorted.
 */
@property (nonatomic,assign) BOOL sortItems;

@end

NS_ASSUME_NONNULL_BEGIN

/**
 * Selection, flag and value API of list boxes and combo boxes.
 *
 * @discussion Flag setters (structure edits) require the form license; selection and combo value setters (value edits)
 *             require the form-fill license. Setters return NO on failure and on success refresh the appearance and
 *             mark the document as modified.
 */
@interface CPDFChoiceWidgetAnnotation (Selection)

/**
 * Selects exactly the items at the given indexes (nil or empty deselects all).
 *
 * @discussion Returns NO if any index is out of range. Reading the selection back by index is not published yet.
 */
- (BOOL)setSelectedItemIndexes:(nullable NSIndexSet *)indexes;

/**
 * Whether the combo box accepts typed text (field flag Edit). Always NO for list boxes.
 */
- (BOOL)isEditable;

/**
 * Sets the Edit flag. Combo boxes only; returns NO for list boxes.
 */
- (BOOL)setEditable:(BOOL)editable;

/**
 * Whether the combo box commits the value as soon as the selection changes (field flag CommitOnSelChange).
 * Always NO for list boxes.
 */
- (BOOL)commitsOnSelectionChange;

/**
 * Sets the CommitOnSelChange flag. Combo boxes only; returns NO for list boxes.
 */
- (BOOL)setCommitsOnSelectionChange:(BOOL)commits;

/**
 * Sets the (UTF-8) text value of a combo box, which may be free text if the box is editable. Combo boxes only.
 *
 * @discussion Setting the value the combo box already has returns YES without marking the document as modified.
 */
- (BOOL)setComboBoxValueUTF8:(nullable NSString *)stringValue;

@end

NS_ASSUME_NONNULL_END
