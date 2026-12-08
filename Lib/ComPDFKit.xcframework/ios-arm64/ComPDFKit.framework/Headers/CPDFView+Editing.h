//
//  CPDFView+Editing.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import <ComPDFKit/ComPDFKit.h>

/**
 * Fill rule of a path object.
 */
typedef NS_ENUM(NSInteger, CPDFEditPathFillType) {
    /// The value could not be read (not a path block, or editing is not active).
    CPDFEditPathFillTypeUnknown = -1,
    /// The path is not filled; only its stroke is drawn.
    CPDFEditPathFillTypeNone    = 0,
    /// Nonzero winding number rule.
    CPDFEditPathFillTypeNonZero = 1,
    /// Even-odd rule.
    CPDFEditPathFillTypeEvenOdd = 2,
};

/**
 * Orientation of a table border segment.
 */
typedef NS_ENUM(NSInteger, CPDFEditTableBorderOrientation) {
    CPDFEditTableBorderOrientationUnknown    = -1,
    CPDFEditTableBorderOrientationHorizontal = 0,
    CPDFEditTableBorderOrientationVertical   = 1,
};

/**
 * Where a table border segment came from.
 */
typedef NS_ENUM(NSInteger, CPDFEditTableBorderSource) {
    CPDFEditTableBorderSourceUnknown   = -1,
    CPDFEditTableBorderSourceAIOnly    = 0,
    CPDFEditTableBorderSourcePdfPath   = 1,
    CPDFEditTableBorderSourcePdfRect   = 2,
    CPDFEditTableBorderSourceGenerated = 3,
};

#pragma mark - CPDFEditArea (Table)

@interface CPDFEditArea (Table)

/**
 * Whether it is table code block.
 *
 * @note A table area is not a text area, so it answers `NO` to all five other
 * `IsXxxArea` queries. Test this one first when dispatching on area type.
 */
- (BOOL)IsTableArea;

@end

#pragma mark - CPDFEditTableArea

/**
 * A table area on an edited page.
 *
 * On iOS a table can only be created manually, through
 * `-[CPDFView createTableWithBounds:rows:columns:page:]` or
 * `-[CPDFView createTableWithConfiguration:bounds:page:]`. Existing page content is
 * never recognized as a table: the iOS core library has no DocumentAI runtime, so
 * there is no table recognition.
 *
 * @note A table is not picked by touch: tapping it does not select, move or resize
 * it. Use the `CPDFView` table methods, plus the generic area methods
 * (`-moveEditArea:point:`, `-removeWithEditArea:` and the layer methods), which
 * accept a table area.
 *
 * @note Cell text is not exposed as a separate `CPDFEditTextArea`. Change it with
 * `-[CPDFView replaceCellTextAtRow:column:text:withEditTableArea:]`.
 *
 * All coordinates are page coordinates (PDF points, origin at the bottom-left of
 * the page). All row/column indices are 0-based. Out-of-range indices are rejected
 * and return a zero value rather than trapping.
 *
 * @warning The object only stays valid while its page remains in editing mode.
 */
@interface CPDFEditTableArea : CPDFEditArea

#pragma mark - Structure

/**
 * Number of logical rows.
 */
@property (nonatomic,readonly) NSInteger rowCount;

/**
 * Number of logical columns.
 */
@property (nonatomic,readonly) NSInteger columnCount;

/**
 * Number of cells; a merged cell counts once.
 */
@property (nonatomic,readonly) NSInteger cellCount;

/**
 * Border frame of a cell, in page coordinates. `CGRectZero` when out of range.
 */
- (CGRect)cellFrameAtRow:(NSInteger)row column:(NSInteger)column;

/**
 * Text reflow frame of a cell, inset from its border frame, in page coordinates.
 * `CGRectZero` when out of range.
 */
- (CGRect)cellContentFrameAtRow:(NSInteger)row column:(NSInteger)column;

/**
 * Find the cell whose border frame contains a page-coordinate point.
 *
 * Merged cells are reported at their anchor position, since a merged region has
 * one frame covering every position it spans.
 *
 * @param point Point in page coordinates — the same space as `bounds` and
 * `cellFrameAtRow:column:`.
 * @param row On success, the 0-based row. May be NULL.
 * @param column On success, the 0-based column. May be NULL.
 * @return `YES` when the point falls inside a cell. `NO` when it lands on the
 * table's outer padding or outside the table entirely, in which case `row` and
 * `column` are untouched.
 */
- (BOOL)cellAtPoint:(CGPoint)point row:(nullable NSInteger *)row column:(nullable NSInteger *)column;

/**
 * Row span of a cell; 1 for an unmerged cell, 0 when out of range.
 */
- (NSInteger)cellRowSpanAtRow:(NSInteger)row column:(NSInteger)column;

/**
 * Column span of a cell; 1 for an unmerged cell, 0 when out of range.
 */
- (NSInteger)cellColumnSpanAtRow:(NSInteger)row column:(NSInteger)column;

#pragma mark - Grid

/**
 * Horizontal grid line positions (y values in page coordinates, decreasing).
 * Count is `rowCount + 1`.
 */
@property (nonatomic,readonly) NSArray<NSNumber *> *_Nonnull rowEdges;

/**
 * Vertical grid line positions (x values in page coordinates, increasing).
 * Count is `columnCount + 1`.
 */
@property (nonatomic,readonly) NSArray<NSNumber *> *_Nonnull columnEdges;

/**
 * Height of a row in points; 0 when out of range.
 */
- (CGFloat)heightOfRow:(NSInteger)row;

/**
 * Width of a column in points; 0 when out of range.
 */
- (CGFloat)widthOfColumn:(NSInteger)column;

#pragma mark - Metadata

/**
 * Table type reported by recognition, for example `STD` or `RIMLESS`. Always
 * empty on iOS, where tables are only created manually.
 */
@property (nonatomic,readonly,nullable) NSString *tableType;

/**
 * Recognition confidence, 0.0 ~ 1.0. Always 0 on iOS, where tables are only
 * created manually.
 */
@property (nonatomic,readonly) CGFloat confidence;

#pragma mark - Border

/**
 * Number of mapped border segments.
 */
@property (nonatomic,readonly) NSInteger borderCount;

/**
 * Geometry of one border segment. Any out parameter may be `NULL`.
 *
 * @param index 0-based segment index.
 * @param orientation Horizontal segments are positioned by y, vertical by x.
 * @param position The segment's fixed coordinate, in page coordinates.
 * @param start The segment's start coordinate along its axis.
 * @param end The segment's end coordinate along its axis.
 * @param width Line width in points.
 * @return `NO` when `index` is out of range, in which case no out parameter is written.
 */
- (BOOL)getBorderAtIndex:(NSInteger)index
             orientation:(nullable CPDFEditTableBorderOrientation *)orientation
                position:(nullable CGFloat *)position
                   start:(nullable CGFloat *)start
                     end:(nullable CGFloat *)end
                   width:(nullable CGFloat *)width;

/**
 * Colour of a border segment, alpha included. `nil` when `index` is out of range.
 */
- (nullable UIColor *)borderColorAtIndex:(NSInteger)index;

/**
 * Alpha of a border segment, 0.0 ~ 1.0.
 */
- (CGFloat)borderAlphaAtIndex:(NSInteger)index;

/**
 * Whether a border segment is dashed.
 */
- (BOOL)isBorderDashedAtIndex:(NSInteger)index;

/**
 * Where a border segment came from.
 */
- (CPDFEditTableBorderSource)borderSourceAtIndex:(NSInteger)index;

@end

#pragma mark - CPDFEditTableConfiguration

/**
 * How a new table should be laid out, for
 * `-[CPDFView createTableWithConfiguration:bounds:page:]`.
 *
 * Leaving `columnWidths` and `rowHeights` at `nil` divides the given bounds
 * evenly, which is what `-createTableWithBounds:rows:columns:page:` does.
 *
 * @note Border appearance (width, colour, dash) is not configurable: the core
 * library only exposes getters for it.
 */
@interface CPDFEditTableConfiguration : NSObject

/**
 * Row count; must be at least 1. Defaults to 1.
 */
@property (nonatomic,assign) NSInteger rows;

/**
 * Column count; must be at least 1. Defaults to 1.
 */
@property (nonatomic,assign) NSInteger columns;

/**
 * Width of each column in points, left to right. Every entry must be positive
 * and the count must equal `columns`.
 *
 * These are absolute sizes, not proportions: the table ends up
 * `sum(columnWidths)` wide and the bounds passed to the create call only fix
 * where its top-left corner sits. Pass `nil` to divide the bounds evenly.
 */
@property (nonatomic,copy,nullable) NSArray<NSNumber *> *columnWidths;

/**
 * Height of each row in points, top to bottom. Every entry must be positive and
 * the count must equal `rows`. Absolute sizes, as with `columnWidths`.
 */
@property (nonatomic,copy,nullable) NSArray<NSNumber *> *rowHeights;

/**
 * Text to put in the cells, row-major: `cellTexts[row][column]`.
 *
 * The array does not have to be complete — missing rows or trailing columns are
 * left empty, and entries beyond the grid are ignored. Pass `nil` for an empty
 * table.
 */
@property (nonatomic,copy,nullable) NSArray<NSArray<NSString *> *> *cellTexts;

@end

#pragma mark - CPDFView+Editing

@interface CPDFView (Editing)

- (BOOL)isEditable;

- (void)discardEditingForPage:(CPDFPage *)page;

- (void)updeteEditTypingAttributes:(NSMutableDictionary <NSAttributedStringKey, id>*)editTypingAttributes;

- (void)updateEditingArea:(CPDFEditArea *)editingArea;

- (void)moveEditArea:(CPDFEditArea *)editArea point:(CGPoint)point;

#pragma mark - Edit Text

- (BOOL)createEmptyStringBounds:(CGRect)rect page:(CPDFPage *)page DEPRECATED_MSG_ATTRIBUTE("use createStringBounds:withAttributes:page:");

- (BOOL)isSelecteditAreaNotEdit;

- (BOOL)isSelectEditCharRange;

/// Add delta font size to current selection (or caret/whole area when no selection).
- (void)addCurrentSelectionFontSize:(CGFloat)fontSize withTextArea:(CPDFEditTextArea *_Nullable)editArea isAutoSize:(BOOL)isAutoSize;

/// Set stroke width for current selection (or whole area when no selection).
- (void)setCurrentSelectionFontStrokeWidth:(CGFloat)width withTextArea:(CPDFEditTextArea *_Nullable)editArea;

/// Set line leading at current selection/caret.
- (void)setCurrentSelectionLineLeading:(CGFloat)lineLeading isMultiple:(BOOL)isMultiple withTextArea:(CPDFEditTextArea *_Nullable)editArea;

/// Set line leading at current selection/caret. Returns YES if success.
- (BOOL)setCurrentSelectionLineLeading:(CGFloat)lineLeading withTextArea:(CPDFEditTextArea *_Nullable)editArea;

/// Get line leading at current selection/caret.
- (CGFloat)currentSelectionLineLeadingWithTextArea:(CPDFEditTextArea *_Nullable)editArea;

/// Set section after-leading at current selection/caret. Returns YES if success.
- (BOOL)setCurrentSelectionSectionAfterLeading:(CGFloat)sectionLeading withTextArea:(CPDFEditTextArea *_Nullable)editArea;

/// Get section after-leading at current selection/caret.
- (CGFloat)currentSelectionSectionAfterLeadingWithTextArea:(CPDFEditTextArea *_Nullable)editArea;

/// Set character spacing for current selection or whole area. Returns YES if success.
- (BOOL)setCurrentSelectionCharacterSpacing:(CGFloat)characterSpacing withTextArea:(CPDFEditTextArea *_Nullable)editArea;

/// Get character spacing for current selection or whole area.
- (CGFloat)currentSelectionCharacterSpacingWithTextArea:(CPDFEditTextArea *_Nullable)editArea;

/// Set per-character spacing array for current selection. Returns YES if success.
- (BOOL)setCurrentSelectionCharacterSpacingArray:(NSArray<NSNumber *> *_Nullable)charspaces withTextArea:(CPDFEditTextArea *_Nullable)editArea;

/// Insert a new section at current selection/caret.
- (void)insertSelectionSectionWithTextArea:(CPDFEditTextArea *_Nullable)editArea;

- (void)cutEditAreaAction;

- (void)pasteEditAreaMatchStyleActionWithPoint:(CGPoint)point;

- (void)pasteEditAreaActionWithPoint:(CGPoint)point;

- (void)copyEditAreaAction;

- (void)selectAllActionWithEditArea:(CPDFEditArea *)editArea;

- (BOOL)isSupportPast;

- (BOOL)isSupportPastMatchStyle;

/**
 * Determine whether a certain range of text is underlined.
 *
 * @discussion Checks the current selection of the text block, or the whole block when nothing is selected.
 * Returns YES when any character in the range is underlined.
 *
 * Known issue (PSO-IF-52): underlines are only recognised in the session that added them; after the document
 * is saved and reopened this returns NO although the underline is still drawn. Internal only until the core is
 * fixed; re-verify against Acrobat after the core update.
 */
- (BOOL)isUnderlineCurrentSelectionByRangeEditArea:(CPDFEditTextArea *)editArea;

/**
 * Determine whether a certain range of text is struck out.
 *
 * @discussion Checks the current selection of the text block, or the whole block when nothing is selected.
 * Returns YES when any character in the range is struck out.
 *
 * Known issue (PSO-IF-52): same as `-isUnderlineCurrentSelectionByRangeEditArea:`, NO after save and reopen.
 * Internal only until the core is fixed; re-verify against Acrobat after the core update.
 */
- (BOOL)isStrikeoutCurrentSelectionByRangeEditArea:(CPDFEditTextArea *)editArea;

#pragma mark - Edit Text Merge / Split

/// Merge multiple text areas into a single text area.
/// All areas must be CPDFEditTextArea and belong to the same page; at least 2 are required.
/// @return The merged text area, or nil on failure.
- (nullable CPDFEditTextArea *)mergeTextAreas:(NSArray<CPDFEditTextArea *> *)textAreas;

/// Split a previously-merged text area back into its original parts.
/// @return The restored text areas, or nil on failure.
- (nullable NSArray<CPDFEditTextArea *> *)splitMergedTextArea:(CPDFEditTextArea *_Nullable)textArea;

/// Query whether a text area was produced by merging (and can therefore be split).
- (BOOL)isMergedTextArea:(CPDFEditTextArea *_Nullable)textArea;

#pragma mark - Edit Area Layer

- (void)moveToTheTopWithEditArea:(CPDFEditArea *_Nullable)editArea;
- (void)moveToTheBottomWithEditArea:(CPDFEditArea *_Nullable)editArea;
- (void)moveForwardWithEditArea:(CPDFEditArea *_Nullable)editArea;
- (void)moveBackwardWithEditArea:(CPDFEditArea *_Nullable)editArea;
- (NSInteger)levelWithEditArea:(CPDFEditArea *_Nullable)editArea;
- (void)insertToLevel:(NSInteger)level withEditArea:(CPDFEditArea *_Nullable)editArea;

#pragma mark - Edit Image

- (void)scaleWithEditImageArea:(CPDFEditImageArea *)editArea scaleX:(CGFloat)scaleX scaleY:(CGFloat)scaleY;

- (BOOL)saveImageToPhotoWithEditImageArea:(CPDFEditImageArea *)editArea;

/**
 * Extracts the image to the specified path.
 *
 * @param editArea The image block; nil uses the current editing area.
 * @param filePath Destination path. Fails when a file already exists there.
 * @param originalImage YES to export the image as stored in the PDF, before the block's crop,
 * rotation, mirroring and scaling; NO exports what the page shows (same as `-extractImageEditArea:filePath:`).
 *
 * @discussion Known issue (PSO-IF-56): once the block has been rotated, the original-image export comes out
 * rotated instead of as stored in the PDF. Internal only until the core is fixed; re-verify against Acrobat after the core update.
 */
- (BOOL)extractImageEditArea:(CPDFEditImageArea *)editArea filePath:(NSString*)filePath originalImage:(BOOL)originalImage;

#pragma mark - Edit Path

- (void)scaleWithEditPathArea:(CPDFEditPathArea *)editArea scaleX:(CGFloat)scaleX scaleY:(CGFloat)scaleY;
- (CGFloat)getRotateWithEditPathArea:(CPDFEditPathArea *)editArea;
- (BOOL)rotateWithEditPathArea:(CPDFEditPathArea *)editArea rotate:(CGFloat)angle;
- (BOOL)horizontalMirrorWithEditPathArea:(CPDFEditPathArea *)editArea;
- (BOOL)verticalMirrorWithEditPathArea:(CPDFEditPathArea *)editArea;
- (CGFloat)pathTransparencyWithEditPathArea:(CPDFEditPathArea *)editArea;
- (BOOL)setPathTransparency:(CGFloat)transparency withEditPathArea:(CPDFEditPathArea *)editArea;
- (CGFloat)pathFillTransparencyWithEditPathArea:(CPDFEditPathArea *)editArea;
- (BOOL)setPathFillTransparency:(CGFloat)transparency withEditPathArea:(CPDFEditPathArea *)editArea;
- (nullable UIColor *)strokeColorWithEditPathArea:(CPDFEditPathArea *)editArea;
- (BOOL)setStrokeColor:(UIColor *)color withEditPathArea:(CPDFEditPathArea *)editArea;
- (nullable UIColor *)fillColorWithEditPathArea:(CPDFEditPathArea *)editArea;
- (BOOL)setFillColor:(UIColor *)color withEditPathArea:(CPDFEditPathArea *)editArea;
/// Get the fill rule of the path; `CPDFEditPathFillTypeUnknown` when the block is not a path or editing is not active.
- (CPDFEditPathFillType)pathFillTypeWithEditPathArea:(CPDFEditPathArea *)editArea;
/// Set the fill rule of the path (undoable). `CPDFEditPathFillTypeNone` removes the fill and keeps the stroke.
- (BOOL)setPathFillType:(CPDFEditPathFillType)fillType withEditPathArea:(CPDFEditPathArea *)editArea;

#pragma mark - Edit Shading

- (void)scaleWithEditShadingArea:(CPDFEditShadingArea *)editArea scaleX:(CGFloat)scaleX scaleY:(CGFloat)scaleY;
- (CGFloat)getRotateWithEditShadingArea:(CPDFEditShadingArea *)editArea;
- (BOOL)rotateWithEditShadingArea:(CPDFEditShadingArea *)editArea rotate:(CGFloat)angle;
- (BOOL)horizontalMirrorWithEditShadingArea:(CPDFEditShadingArea *)editArea;
- (BOOL)verticalMirrorWithEditShadingArea:(CPDFEditShadingArea *)editArea;
- (BOOL)cutWithEditShadingArea:(CPDFEditShadingArea *)editArea rect:(CGRect)rect;
- (BOOL)setShadingTransparency:(CGFloat)transparency withEditShadingArea:(CPDFEditShadingArea *)editArea;
- (CGFloat)shadingTransparencyWithEditShadingArea:(CPDFEditShadingArea *)editArea;

#pragma mark - Edit Form

- (BOOL)translateWithEditFormArea:(CPDFEditFormArea *)editArea offsetX:(CGFloat)offsetX offsetY:(CGFloat)offsetY;
- (BOOL)translateFormWithEditFormArea:(CPDFEditFormArea *)editArea offsetX:(CGFloat)offsetX offsetY:(CGFloat)offsetY;
- (BOOL)scaleWithEditFormArea:(CPDFEditFormArea *)editArea scaleX:(CGFloat)scaleX scaleY:(CGFloat)scaleY;
- (CGFloat)getRotateWithEditFormArea:(CPDFEditFormArea *)editArea;
- (BOOL)rotateWithEditFormArea:(CPDFEditFormArea *)editArea rotate:(CGFloat)angle;
- (NSInteger)objectCountWithEditFormArea:(CPDFEditFormArea *)editArea;

#pragma mark - Edit Table

// Tables can only be created manually on iOS; there is no table recognition.
// All indices are 0-based and all coordinates are page coordinates. Every
// structural change and cell-text change is recorded on the edit page's undo
// stack, except through the `recordUndo:` variants called with `NO`. The page
// must be in editing mode and currently displayed.
//
// Passing `nil` as `editArea` uses `-[CPDFView editingArea]` when it is a table.

/**
 * Every table area on a page, in the edit page's area order. Empty when the page
 * is not being edited or holds no table.
 *
 * @param page The page; `nil` uses the current page.
 */
- (NSArray<CPDFEditTableArea *> *_Nonnull)tableAreasForPage:(CPDFPage *_Nullable)page;

#pragma mark - Edit Table / Cell Content

/**
 * Replace all text in a cell.
 *
 * @param row 0-based row. Merged cells are addressed by their anchor position.
 * @param column 0-based column.
 * @param text The new text; `nil` or empty clears the cell's text.
 * @return `NO` when the table is not on a page being edited or the cell does not exist.
 */
- (BOOL)replaceCellTextAtRow:(NSInteger)row
                      column:(NSInteger)column
                        text:(NSString *_Nullable)text
           withEditTableArea:(CPDFEditTableArea *_Nullable)editArea;

/**
 * Replace all text in a cell, choosing whether the change is recorded on the
 * undo stack.
 *
 * `-replaceCellTextAtRow:column:text:withEditTableArea:` is this method with
 * `recordUndo` set to `YES`.
 *
 * @param recordUndo `NO` applies the change without an undo step. Use it only for
 * content the user should not be able to step back through, such as filling in a
 * table right after creating it.
 */
- (BOOL)replaceCellTextAtRow:(NSInteger)row
                      column:(NSInteger)column
                        text:(NSString *_Nullable)text
           withEditTableArea:(CPDFEditTableArea *_Nullable)editArea
                  recordUndo:(BOOL)recordUndo;

/**
 * Clear a cell's content without changing the table structure.
 */
- (BOOL)clearCellContentAtRow:(NSInteger)row
                       column:(NSInteger)column
            withEditTableArea:(CPDFEditTableArea *_Nullable)editArea;

#pragma mark - Edit Table / Structure

/**
 * Merge the closed rectangular range [fromRow,fromColumn]..[toRow,toColumn].
 *
 * @return `NO` when the range is out of bounds, degenerate, or would cut through
 * an existing merged cell.
 */
- (BOOL)mergeCellsFromRow:(NSInteger)fromRow
               fromColumn:(NSInteger)fromColumn
                    toRow:(NSInteger)toRow
                 toColumn:(NSInteger)toColumn
        withEditTableArea:(CPDFEditTableArea *_Nullable)editArea;

/**
 * Split a merged cell back into 1x1 cells.
 *
 * @return `NO` for a cell that is not merged.
 */
- (BOOL)splitCellAtRow:(NSInteger)row
                column:(NSInteger)column
     withEditTableArea:(CPDFEditTableArea *_Nullable)editArea;

/**
 * Insert a row at `row`, above it when `above` is `YES`, below otherwise.
 *
 * @return `NO` when the insertion would cut through a merged cell.
 */
- (BOOL)insertRowAt:(NSInteger)row
              above:(BOOL)above
  withEditTableArea:(CPDFEditTableArea *_Nullable)editArea;

/**
 * Insert a column at `column`, to its left when `left` is `YES`, to its right otherwise.
 *
 * @return `NO` when the insertion would cut through a merged cell.
 */
- (BOOL)insertColumnAt:(NSInteger)column
                  left:(BOOL)left
     withEditTableArea:(CPDFEditTableArea *_Nullable)editArea;

/**
 * Delete a row.
 *
 * @return `NO` when only one row remains or the deletion would cut a merged cell anchor.
 */
- (BOOL)deleteRowAt:(NSInteger)row withEditTableArea:(CPDFEditTableArea *_Nullable)editArea;

/**
 * Delete a column.
 *
 * @return `NO` when only one column remains or the deletion would cut a merged cell anchor.
 */
- (BOOL)deleteColumnAt:(NSInteger)column withEditTableArea:(CPDFEditTableArea *_Nullable)editArea;

#pragma mark - Edit Table / Size

/**
 * Set a row's height in points. `newHeight` must be positive.
 */
- (BOOL)resizeRowAt:(NSInteger)row
          newHeight:(CGFloat)newHeight
  withEditTableArea:(CPDFEditTableArea *_Nullable)editArea;

/**
 * Set a column's width in points. `newWidth` must be positive.
 */
- (BOOL)resizeColumnAt:(NSInteger)column
              newWidth:(CGFloat)newWidth
     withEditTableArea:(CPDFEditTableArea *_Nullable)editArea;

#pragma mark - Edit Table / Clipboard

/**
 * Copy a cell range to the general pasteboard.
 *
 * Writes tab-separated text as the plain-text representation and
 * Excel-compatible HTML (`public.html`), so the range can be pasted into
 * spreadsheet apps. The HTML form preserves merged cells; the plain-text form
 * does not.
 */
- (BOOL)copyCellsFromRow:(NSInteger)fromRow
              fromColumn:(NSInteger)fromColumn
                   toRow:(NSInteger)toRow
                toColumn:(NSInteger)toColumn
       withEditTableArea:(CPDFEditTableArea *_Nullable)editArea;

/**
 * Paste the general pasteboard's contents into the table at (row, column).
 *
 * Cells copied with `-copyCellsFromRow:fromColumn:toRow:toColumn:withEditTableArea:`
 * keep their merged cells; any other pasteboard text is read as tab-separated
 * rows. The table auto-expands when the pasted data exceeds its current bounds.
 *
 * @param row 0-based row; `rowCount` appends below the last row.
 */
- (BOOL)pasteCellsAtRow:(NSInteger)row
                 column:(NSInteger)column
      withEditTableArea:(CPDFEditTableArea *_Nullable)editArea;

/**
 * Whether the general pasteboard currently holds data a table can accept.
 */
- (BOOL)isSupportPasteCellsWithEditTableArea:(CPDFEditTableArea *_Nullable)editArea;

#pragma mark - Edit Table / Create

/**
 * Create an empty table with an evenly divided grid, and select it.
 *
 * This is the only way to get a table on iOS: existing page content is never
 * recognized as a table. The creation is recorded on the undo stack.
 *
 * @param bounds The table frame in page coordinates.
 * @param rows Row count; must be at least 1.
 * @param columns Column count; must be at least 1.
 * @param page The page to add the table to; `nil` uses the current page. It must
 * be in editing mode and currently displayed.
 * @return The new table area, or `nil` on failure.
 */
- (nullable CPDFEditTableArea *)createTableWithBounds:(CGRect)bounds
                                                 rows:(NSInteger)rows
                                              columns:(NSInteger)columns
                                                 page:(CPDFPage *_Nullable)page;

/**
 * Create an empty table with an evenly divided grid, choosing whether the
 * creation is recorded on the undo stack, and select it.
 *
 * `-createTableWithBounds:rows:columns:page:` is this method with `recordUndo`
 * set to `YES`.
 *
 * @param recordUndo `NO` adds the table without an undo step, so undo cannot
 * remove it; it can still be deleted with `-removeWithEditArea:`.
 */
- (nullable CPDFEditTableArea *)createTableWithBounds:(CGRect)bounds
                                                 rows:(NSInteger)rows
                                              columns:(NSInteger)columns
                                                 page:(CPDFPage *_Nullable)page
                                           recordUndo:(BOOL)recordUndo;

/**
 * Create a table laid out to `configuration` — column widths, row heights and
 * initial cell text in one call — and select it.
 *
 * `configuration.columnWidths` and `rowHeights` are absolute point sizes, so the
 * table measures `sum(columnWidths)` × `sum(rowHeights)` and only the top-left
 * corner of `bounds` is used. When both are `nil` the grid is divided evenly and
 * `bounds` is used as-is.
 *
 * Returns `nil` when the row/column count is below 1, when a supplied size array
 * does not match that count or holds a non-positive value, or when `bounds` is
 * empty. Cell text that does not fit the grid is ignored rather than rejected.
 *
 * @param configuration The layout to build. Must not be `nil`.
 * @param bounds Anchors the table's top-left corner in page coordinates; also
 * supplies the size for whichever of the two size arrays is `nil`.
 * @param page The page to add the table to; `nil` uses the current page. It must
 * be in editing mode and currently displayed.
 * @return The new table area, or `nil` on failure.
 */
- (nullable CPDFEditTableArea *)createTableWithConfiguration:(CPDFEditTableConfiguration *_Nonnull)configuration
                                                      bounds:(CGRect)bounds
                                                        page:(CPDFPage *_Nullable)page;

@end
