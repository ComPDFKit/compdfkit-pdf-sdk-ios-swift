//
//  CPDFPage.h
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
#import <ComPDFKit/CPDFDocument.h>

extern NSNotificationName const CPDFPageEditingDidChangedNotification;

/**
 * The following box types may be used with CPDFPage drawing and bounds-setting methods.
 * See the Adobe PDF Specification for more information on box types, units, and coordinate systems.
 */
typedef NS_ENUM(NSInteger, CPDFDisplayBox) {
    /** A rectangle defining the boundaries of the physical medium for display or printing, expressed in default user-space units. */
    CPDFDisplayMediaBox = 0,
    /** A rectangle defining the boundaries of the visible region , expressed in default user-space units. Default value equal to CPDFDisplayMediaBox. */
    CPDFDisplayCropBox = 1,
    /** A rectangle defining the boundaries of the clip region for the page contents in a production environment. Default value equal to CPDFDisplayCropBox. */
    CPDFDisplayBleedBox = 2,
    /** A rectangle defining the intended boundaries of the finished page. Default value equal to CPDFDisplayCropBox. */
    CPDFDisplayTrimBox = 3,
    /** A rectangle defining the boundaries of the page’s meaningful content including surrounding white space intended for display. Default value equal to CPDFDisplayCropBox. */
    CPDFDisplayArtBox = 4
};

@interface CPDFPageDrawRectOptions : NSObject

@property (nonatomic,retain) CPDFKitPlatformColor *backgroundColor;

@property (nonatomic,assign) BOOL isDrawDrakMode;

@property (nonatomic,assign) CGFloat scale;

@property (nonatomic,assign) BOOL isDrawAnnot;

/** 1~6*/
@property (nonatomic,assign) CGFloat renderZoom;

@end

extern NSNotificationName const CPDFPageDidLoadAnnotationNotification;
extern NSNotificationName const CPDFPageDidAddAnnotationNotification;
extern NSNotificationName const CPDFPageDidUpdateAnnotationNotification;
extern NSNotificationName const CPDFPageDidRemoveAnnotationNotification;
extern NSNotificationName const CPDFPageDidFindSearchChangeNotification;
extern NSString * const CPDFPageAnnotationNotificationAnnotationKey;

@class CPDFDocument, CPDFAnnotation, CPDFSelection;
#if TARGET_OS_IPHONE
@class CPDFProgressiveRenderSession, CPDFProgressiveRenderOptions;
#endif

/**
 * Which text of an annotation a CPDFAnnotationSearchResult was found in.
 */
typedef NS_ENUM(NSInteger, CPDFAnnotationTextSource) {
    /** The annotation's note (its /Contents), as returned by -[CPDFAnnotation contents]. */
    CPDFAnnotationTextSourceContents = 0,
    /** A form field's displayed value. For a choice field this is the display text, not the export value. */
    CPDFAnnotationTextSourceFieldValue = 1,
    /** One entry of a combo box or list box option list, selected or not; see itemIndex. */
    CPDFAnnotationTextSourceOptionItem = 2,
    /** A push button's caption. */
    CPDFAnnotationTextSourceButtonCaption = 3
};

/**
 * Result of flattening a single annotation into the page content.
 */
typedef NS_ENUM(NSInteger, CPDFAnnotationFlattenStatus) {
    /** The annotation could not be flattened; the page is unchanged. */
    CPDFAnnotationFlattenStatusFailed = 0,
    /** The annotation's appearance was merged into the page content and the annotation was removed. */
    CPDFAnnotationFlattenStatusSuccess = 1,
    /** The core reported nothing to flatten; the page is unchanged. */
    CPDFAnnotationFlattenStatusNothingToDo = 2
};

/**
 * One hit found by -[CPDFPage searchAnnotationsWithString:options:]. An annotation whose text contains
 * the query several times produces one result per hit. Results are read-only snapshots and are not
 * updated when the annotation is later edited.
 */
@interface CPDFAnnotationSearchResult : NSObject

- (instancetype)init NS_UNAVAILABLE;

/** Index of the page the annotation is on. */
@property (nonatomic,readonly) NSUInteger pageIndex;

/**
 * The annotation containing the hit, taken from the page's annotations array.
 *
 * @discussion nil when the hit cannot be mapped to an object of that array, for example a reply note
 * (replies are not listed in annotations), a form field that is not in the page's /Annots array, or an
 * annotation dictionary stored inline (without an object number).
 */
@property (nonatomic,readonly) CPDFAnnotation *annotation;

/** The annotation rectangle, in page space. Available even when annotation is nil. */
@property (nonatomic,readonly) CGRect bounds;

/** Which text of the annotation the hit is in. */
@property (nonatomic,readonly) CPDFAnnotationTextSource textSource;

/** Zero-based position in the option list for CPDFAnnotationTextSourceOptionItem hits; -1 for every other source. */
@property (nonatomic,readonly) NSInteger itemIndex;

/** Range of the hit within the text named by textSource, in UTF-16 code units (NSString indexes). */
@property (nonatomic,readonly) NSRange range;

/** The matched text. */
@property (nonatomic,readonly) NSString *matchedText;

/**
 * Where the hit is drawn by the annotation's appearance, four points per quadrilateral
 * (counter-clockwise from the bottom-left corner of the run), as NSValue-wrapped CGPoint (NSPoint on
 * macOS) in page space.
 *
 * @discussion Empty when the hit cannot be located in the appearance: the annotation draws no text,
 * has no appearance stream, or is a combo box option (only drawn while the list is open). An empty
 * array means "unknown", not "zero extent".
 */
@property (nonatomic,readonly) NSArray<NSValue *> *quadPoints;

@end

/**
 * Which annotation appearance -[CPDFPage flattenAnnotationsWithMode:] burns into the page content.
 */
typedef NS_ENUM(NSInteger, CPDFPageFlattenMode) {
    /** The appearance shown on screen. This is what -[CPDFDocument writeFlattenToURL:isSaveFontSubset:] uses. */
    CPDFPageFlattenModeDisplay = 0,
    /** The appearance used for printing. */
    CPDFPageFlattenModePrint
};

/**
 * Result of -[CPDFPage flattenAnnotationsWithMode:].
 */
typedef NS_ENUM(NSInteger, CPDFPageFlattenStatus) {
    /** The page could not be flattened, or the license does not allow flattening. */
    CPDFPageFlattenStatusFailed = 0,
    /** The annotations were flattened into the page content. */
    CPDFPageFlattenStatusSuccess,
    /** The page had nothing to flatten; it was left unchanged. */
    CPDFPageFlattenStatusNothingToDo
};

/**
 * CPDFPage, a subclass of NSObject, defines methods used to render PDF pages and work with annotations, text, and selections.
 *
 * @discussion CPDFPage is a logical representation of a PDF document's page. Your application instantiates a CPDFPage object by asking for one from a CPDFDocument object.
 * For simple display and navigation of PDF documents within your application, you don't need to use CPDFPage. You need only use CPDFView.
 *
 * @note CPDFPage no longer conforms to NSCopying. Use -[CPDFDocument addPage:atIndex:] to insert a page from another document.
 */
@interface CPDFPage : NSObject

#pragma mark - Accessors

/**
 * Returns the CPDFDocument object with which the page is associated.
 */
@property (nonatomic,readonly) CPDFDocument *document;

/**
 * Returns the label for the page.
 *
 * @discussion Typically, the label is “1” for the first page, “2” for the second page, and so on, but nonnumerical labels are also possible (such as “xxi”, “4-1” and so on).
 */
@property (nonatomic,readonly) NSString *label;

/**
 * Returns the index for the page.
 *
 * @discussion Typically, the index is “0” for the first page, “1” for the second page,defualt 0.
 */
@property (nonatomic,readonly) NSUInteger pageIndexInteger;

/**
 * Returns the bounds for the specified PDF display box.
 *
 * @see CPDFDisplayBox
 */
- (CGRect)boundsForBox:(CPDFDisplayBox)box;

/**
 * Sets the bounds for the specified box.
 *
 * @discussion If the box does not exist, this method creates it for you.
 * @see CPDFDisplayBox
 */
- (void)setBounds:(CGRect)bounds forBox:(CPDFDisplayBox)box;

/**
 * Sets the rotation angle for the page in degrees.
 *
 * @discussion Rotation on a page. Must be 0, 90, 180 or 270 (negative rotations will be "normalized" to one of 0, 90, 180 or 270).
 * Some PDF's have an inherent rotation and so -[rotation] may be non-zero when a PDF is first opened.
 */
@property (nonatomic,assign) NSInteger rotation;

@property (nonatomic,readonly) CGRect bounds;

@property (nonatomic,readonly) CGRect cropBounds;

/**
 * Returns the size of page after rotation.
 */
@property (nonatomic,readonly) CGSize size;

#pragma mark - Annotations

/**
 * Returns an array containing the page’s annotations.
 *
 * @discussion The elements of the array will most likely be typed to subclasses of the CPDFAnnotation class.
 */
@property (nonatomic,readonly) NSArray<CPDFAnnotation *> *annotations;
- (void)reloadAnnotations;

/**
 * Removes the specified annotation from the page.
 */
- (void)removeAnnotation:(CPDFAnnotation *)annotation;

/**
 * Attaches a previously created annotation to this page.
 *
 * @discussion This method performs the wrapper-side registration sequence:
 *   AcroForm registration (for signature widgets), appearance stream generation,
 *   @c annotations array update, and @c CPDFPageDidUpdateAnnotationNotification
 *   notification.
 *
 *   Use this in combination with @c -[CPDFAnnotation initWithPage:document:] for a
 *   two-step create-then-attach workflow (suitable for Undo/KVO).
 *
 * @param annotation  An annotation created via @c -initWithPage:document: (or a
 *                    parameterised variant) for this page, and not already present
 *                    in this page's annotations array.
 */
- (void)updateAndAddAnnotation:(CPDFAnnotation *)annotation;

/**
 * Adds a reference to an existing annotation object of the same document to this page.
 *
 * @discussion No copy is made: this page's /Annots array refers to the same indirect PDF object
 * as the source page (for example both pages list "12 0 R"). All properties are shared, including
 * the bounds, contents, appearance stream and custom properties, so an edit on one page appears on
 * every page that references the object. Each page needs its own refresh after an edit.
 *
 * The source annotation must belong to a page of this document. Widgets (including signature
 * fields), popups and annotations with a reply or popup relationship are rejected. Adding the same
 * object to a page twice returns the existing annotation without adding a duplicate.
 *
 * Sharing one annotation object between pages is a non-standard PDF extension: other PDF viewers,
 * format conversions and XFDF / JSON export may not keep the shared identity. Use
 * -[CPDFAnnotation copyToPage:] for an independent copy.
 *
 * @param annotation The annotation to reference from this page.
 * @return The annotation as seen on this page, or nil if it cannot be referenced.
 */
- (CPDFAnnotation *)addAnnotationReference:(CPDFAnnotation *)annotation;
/**
 * Removes all annotations from the page.
 */
- (void)removeAllAnnotations;

/**
 * Returns the annotation, if there is one, at the specified point.
 *
 * @discussion Use this method for hit-testing based on the current cursor position. If more than one annotation shares the specified point,
 * the frontmost (or topmost) one is returned (the annotations are searched in reverse order of their appearance in the PDF data file). Returns NULL if there is no annotation at point.
 * Specify the point in page space. Page space is a coordinate system with the origin at the lower-left corner of the current page.
 */
- (CPDFAnnotation *)annotationAtPoint:(CGPoint)point;
- (BOOL)annotation:(CPDFAnnotation *)annotation atPoint:(CGPoint)point;

/**
 * Searches the text of the page's annotations: markup notes (/Contents), form field values, combo box
 * and list box option items, and push button captions.
 *
 * @discussion Popup annotations are skipped because their text duplicates the parent annotation.
 * Supported options are CPDFSearchCaseSensitive and CPDFSearchMatchWholeWord; CPDFSearchConsecutive has no
 * effect here. Returns an empty array for an empty string or when nothing matches.
 * @see CPDFSearchOptions
 */
- (NSArray<CPDFAnnotationSearchResult *> *)searchAnnotationsWithString:(NSString *)string options:(CPDFSearchOptions)options;

/**
 * Flattens one annotation of the page: its appearance is merged into the page content and the
 * annotation is removed from the page.
 *
 * @discussion forPrint selects the core's print flatten mode (YES) or normal-display mode (NO). The
 * annotation's normal appearance stream is what gets merged; an annotation without an appearance stream
 * leaves nothing visible behind. On CPDFAnnotationFlattenStatusSuccess the annotation is removed from
 * annotations, the page content is reloaded and CPDFPageDidRemoveAnnotationNotification is posted for it;
 * other annotations of the page keep their objects. Returns CPDFAnnotationFlattenStatusFailed when the
 * annotation is nil, not in this page's annotations, or the core fails; the page is then unchanged.
 */
- (CPDFAnnotationFlattenStatus)flattenAnnotation:(CPDFAnnotation *)annotation forPrint:(BOOL)forPrint;

#pragma mark - Conversion

/**
 * This transform correctly rotates and offsets based on the given page's rotation property.
 */
- (CGAffineTransform)transform;

#pragma mark - Rendering
/**
 * Convenience function that returns an image of this page, with annotations.
 */
- (CPDFKitPlatformImage *)thumbnailOfSize:(CGSize)size;

/**
 * Convenience function that returns an image of this page's bound.
 */
- (CPDFKitPlatformImage *)renderPageOfRect:(CGRect)rect pageDrawRectOptions:(CPDFPageDrawRectOptions *)pageDrawRectOptions;

/**
 * Convenience function that returns an image of this page, with annotations.
 */
- (void)thumbnailOfSize:(CGSize)size
              needReset:(BOOL)reset
        backgroundColor:(CPDFKitPlatformColor *)backgroundColor
             completion:(void (^)(CPDFKitPlatformImage *image))completion
    DEPRECATED_MSG_ATTRIBUTE("use thumbnailOfSize:needReset:drawWithBox:backgroundColor:completion:");

- (void)thumbnailOfSize:(CGSize)size
              needReset:(BOOL)reset
            drawWithBox:(CPDFDisplayBox)displayBox
        backgroundColor:(CPDFKitPlatformColor *)backgroundColor
             completion:(void (^)(CPDFKitPlatformImage *image))completion;

#pragma mark - Find
/**
 *Page number search for content editing*
 */
- (NSArray<CPDFSelection *> *)findEditString:(NSString *)string withOptions:(CPDFSearchOptions)options;

#pragma mark - Combine
/**
 * Combine Page.
 *
 * @discussion The content of the page is Combine into the current page, but the page will not be automatically deleted.
 */
- (BOOL)CombinePageWithPage:(CPDFPage *)page;

/**
 * Releases the page's parsed content and rendering caches without closing the
 * page or removing annotations. A page in use by rendering, editing, or search
 * is left unchanged. Content is parsed again when needed.
 */
- (void)releaseParsedContent;

#pragma mark - Text

/**
 * Returns the number of characters on the page, including whitespace characters.
 *
 * @discussion Number of characters on the page (including linefeeds and spaces inserted).
 */
@property (nonatomic,readonly) NSUInteger numberOfCharacters;

/**
 * Returns the bounds, in page space, of the character at the specified index.
 *
 * @discussion In the unlikely event that there is more than one character at the specified index point, only the bounds of the first character is returned.
 * Page space is a coordinate system with the origin at the lower-left corner of the current page. Note that the bounds returned are not guaranteed to have integer coordinates.
 */
- (CGRect)characterBoundsAtIndex:(NSInteger)index;

/**
 * Returns the character index value for the specified point in page space.
 *
 * @discussion Returns the index of the first character if multiple characters are at this point. If there is no character at the specified point, the method returns -1.
 * Page space is a coordinate system with the origin at the lower-left corner of the current page.
 */
- (NSInteger)characterIndexAtPoint:(CGPoint)point;

/**
 * Returns an NSString object representing the text on the page.
 *
 * @discussion String (with linefeeds and in some cases spaces inserted) representing the text on the page.
 */
@property (nonatomic,readonly) NSString *string;

/**
 * Returns the text enclosed within the specified rectangle, expressed in page coordinates.
 *
 * @discussion Given a rect in page-space, returns a selection representing enclosed text on page.
 */
- (NSString *)stringForRect:(CGRect)rect;

/**
 * Returns the text enclosed within the specified range.
 */
- (NSString *)stringForRange:(NSRange)range;

/**
 * Returns the text enclosed within the specified range.
 */
- (NSString *)stringForLocation:(NSUInteger)location length:(NSUInteger)length;

#pragma mark - Selections

/**
 * Returns the text contained within the specified range.
 *
 * @discussion Given a range, returns a selection representing text within that range. Will clamp any range that goes out of bounds. Will return NULL for an empty selection.
 */
- (CPDFSelection *)selectionForRange:(NSRange)range;

/**
 * Given a rect in page-space, returns a selection representing enclosed text on page.
 *
 */
- (CPDFSelection *)selectionForRect:(CGRect)rect;

#pragma mark - Redact

/**
 * Applies redaction annotations in the page.
 */
- (void)applyRedactions;

#pragma mark - Flatten

/**
 * Flattens the annotations of this page into its content, in place.
 *
 * @discussion Unlike -[CPDFDocument writeFlattenToURL:isSaveFontSubset:], which writes a flattened copy
 * of the whole document, this changes only this page of the receiver's document; the other pages
 * keep their annotations. After a successful call the flattened annotations are no longer in
 * annotations; do not keep using CPDFAnnotation objects of this page obtained before the call.
 * The form fields of flattened widgets are removed from the document's form field list as well.
 *
 * @param mode Which appearance to flatten.
 * @return The outcome. CPDFPageFlattenStatusNothingToDo means the page was not changed.
 */
- (CPDFPageFlattenStatus)flattenAnnotationsWithMode:(CPDFPageFlattenMode)mode;

@end

NS_ASSUME_NONNULL_BEGIN

/**
 * Direct content erasure.
 */
@interface CPDFPage (Erasure)

/**
 * Permanently erases the page content (text, images, paths) inside a rectangle, without creating a redact annotation.
 *
 * @param rect Rectangle in page coordinates. Must not be empty.
 * @return YES if the content was erased; NO if the rect is empty, the page is invalid, the Security Redaction license is
 *         missing or the core failed. On success the document is marked as modified and the page render cache is dropped.
 *
 * @discussion Annotations of the page are reloaded after a successful call.
 */
- (BOOL)erasureRedactFromRect:(CGRect)rect NS_SWIFT_NAME(erasureRedact(from:));

@end

NS_ASSUME_NONNULL_END

#if TARGET_OS_IPHONE

NS_ASSUME_NONNULL_BEGIN

/**
 * Color separation (output preview).
 *
 * @discussion Requires the Separation license. Load the separation data of a page with a CMYK ICC profile first, then read
 * the ink coverage at a point or render the page with some channels hidden. The separation colors used by the whole document
 * are listed by -[CPDFDocument separationColors].
 */
@interface CPDFPage (Separation)

/**
 * Loads the separation (output preview) data of the page using a CMYK ICC profile.
 *
 * @discussion Must be called before -separationIntensitiesAtPoint: and -separationImageWithSize:hiddenChannelIndexes:.
 * The data stays loaded until -unloadSeparation is called or the page is reloaded. Requires the Separation license.
 *
 * Data that is not an ICC profile (shorter than the 128-byte header, without the 'acsp' signature, or declaring a size
 * larger than the data) is rejected and the method returns NO. The SDK checks this itself because the core library
 * accepts such data (known core issue PSO-IF-31).
 *
 * @param iccData The ICC profile data used to convert colors to the output color space.
 * @return YES if the separation data was loaded.
 */
- (BOOL)loadSeparationWithICCData:(NSData *)iccData;

/**
 * Releases the separation data loaded by -loadSeparationWithICCData:.
 *
 * @discussion Does nothing if no separation data is loaded.
 *
 * C++: pso::pdf::Page::RemoveSepColor() (pso/pdf/page.h:426).
 */
- (void)unloadSeparation;

/**
 * Returns the ink coverage of each separation channel at a point.
 *
 * @discussion Keys are channel indexes as reported by the core library, values are coverage percentages (0-100).
 * The point is passed to the core library unchanged (expected in page space).
 * Returns an empty dictionary if no separation data is loaded.
 */
- (NSDictionary<NSNumber *, NSNumber *> *)separationIntensitiesAtPoint:(CGPoint)point;

/**
 * Renders the page with the given separation channels hidden.
 *
 * @param size The size of the image in pixels; the page is scaled to fill it.
 * @param indexes Channel indexes (same numbering as -separationIntensitiesAtPoint:) to hide. May be empty.
 * @return The rendered image, or nil if no separation data is loaded or rendering failed.
 */
- (nullable CPDFKitPlatformImage *)separationImageWithSize:(CGSize)size hiddenChannelIndexes:(NSIndexSet *)indexes;

@end

NS_ASSUME_NONNULL_END

#endif

#if TARGET_OS_IPHONE

NS_ASSUME_NONNULL_BEGIN

/**
 * The kind of a page content element.
 */
typedef NS_ENUM(NSInteger, CPDFPageElementType) {
    /// A text object.
    CPDFPageElementTypeText = 1,
    /// A path (vector graphics) object.
    CPDFPageElementTypePath,
    /// An image object.
    CPDFPageElementTypeImage,
    /// A shading (smooth gradient) object.
    CPDFPageElementTypeShading,
    /// A Form XObject.
    CPDFPageElementTypeForm,
};

/**
 * Which kinds of page content elements -[CPDFPage pageElementsWithTypes:] returns.
 */
typedef NS_OPTIONS(NSUInteger, CPDFPageElementTypes) {
    CPDFPageElementTypesText = 1 << 0,
    CPDFPageElementTypesPath = 1 << 1,
    CPDFPageElementTypesImage = 1 << 2,
    CPDFPageElementTypesShading = 1 << 3,
    CPDFPageElementTypesForm = 1 << 4,
    CPDFPageElementTypesAll = 0x1F,
};

/**
 * One element of the page content (a text, path, image, shading or Form XObject object).
 */
@interface CPDFPageElement : NSObject

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/**
 * The kind of the element.
 */
@property (nonatomic, readonly) CPDFPageElementType type;

/**
 * The bounding box of the element in page space (PDF user space, origin at the bottom-left of the
 * unrotated page, as -[CPDFPage boundsForBox:] uses).
 */
@property (nonatomic, readonly) CGRect bounds;

@end

/**
 * Page content elements, scaling with content and path XML.
 */
@interface CPDFPage (PageContent)

/**
 * Returns all content elements of the page: texts, paths, images, shadings and Form XObjects.
 *
 * @discussion Same as -pageElementsWithTypes: with CPDFPageElementTypesAll.
 */
- (NSArray<CPDFPageElement *> *)pageElements;

/**
 * Returns the content elements of the page of the given kinds.
 *
 * @discussion The objects inside Form XObjects are listed as well (Form XObjects are traversed recursively).
 * Annotations are not page content and are not listed. Returns an empty array when the page has no such element.
 *
 * C++: pso::pdf::Page::GetPageElements(PageElementFlag) (pso/pdf/page.h:239).
 * @param types The kinds of elements to return.
 */
- (NSArray<CPDFPageElement *> *)pageElementsWithTypes:(CPDFPageElementTypes)types;

/**
 * Scales the page and its content to a new size.
 *
 * @discussion The media box and crop box are set to bounds and the page content is scaled to fill it.
 * bounds must start at the origin (0, 0) and have a finite, positive width and height; otherwise the method returns
 * NO without changing the page. The page is reloaded afterwards and CPDFDocumentPageDataDidChangeNotification is
 * posted, as for -setBounds:forBox:.
 *
 * Limitation: annotations are not scaled with the content. Only their rectangles change; their geometry (ink
 * points, vertices, line points) and border width keep the old values, and an appearance regenerated later uses
 * the old geometry again. Flatten or adjust annotations yourself if they must follow the content.
 *
 * C++: pso::pdf::Page::ScalePageWithElement(PSO_RECT) (pso/pdf/page.h:174).
 * @param bounds The new page size in points, with origin (0, 0).
 * @return YES if the page was scaled.
 */
- (BOOL)scaleWithContentToBounds:(CGRect)bounds;

/**
 * Exports the geometry of the paths in an area of the page as XML.
 *
 * @discussion The XML lists the points of each path, for example
 * <Paths><Path><Point x="100" y="600"/>...</Path></Paths>. Only the geometry is exported, not colors, line widths
 * or curve control information. Returns @"<Paths/>" (with a trailing newline) when the area holds no path.
 *
 * C++: pso::pdf::Page::GetPathXML(PSO_RECT) (pso/pdf/page.h:292).
 * @param rect The area in page space.
 * @return The XML, or nil if the page could not be loaded.
 */
- (nullable NSString *)pathXMLInRect:(CGRect)rect;

/**
 * Checks path XML exported by -pathXMLInRect: against the paths in an area of the page.
 *
 * @discussion Limitation of this version: the page is never changed. The method returns YES only when the XML was
 * exported from the same area of this page, and NO for another area or page, so you
 * cannot use path XML to copy paths between pages or areas.
 *
 * C++: pso::pdf::Page::ReadPathXML(PSO_RECT, const char*, int) (pso/pdf/page.h:293).
 * @param pathXML XML in the format returned by -pathXMLInRect:.
 * @param rect The area in page space.
 */
- (BOOL)importPathXML:(NSString *)pathXML inRect:(CGRect)rect;

@end

/**
 * Searches the text of one page forward and backward from a start position.
 *
 * @discussion Begin a search with -beginSearchWithString:options:startCharacterIndex:, then call -findNext and
 * -findPrevious, which share one cursor: -findNext returns the next result after the last one returned and
 * -findPrevious the one before it. Neither wraps around; they return nil at the end or the start of the page, and
 * the cursor stays on the last result returned. Call -close when done (it is also called when the searcher is
 * released).
 *
 * The core library keeps a single search per page, shared with the text search of CPDFDocument. Only one search can
 * be active on a page at a time: a searcher cannot begin while another search is active on the page, and while a
 * searcher is active, other searches (such as -[CPDFDocument findString:fromSelection:withOptions:]) find no results
 * on the page and -[CPDFPage releaseParsedContent] leaves the page unchanged. The search is ended when the page
 * is reloaded (for example by editing the page). After that, -findNext and -findPrevious return nil until
 * a new search is begun.
 */
@interface CPDFTextSearcher : NSObject

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/**
 * Creates a searcher for a page.
 */
- (instancetype)initWithPage:(CPDFPage *)page NS_DESIGNATED_INITIALIZER;

/**
 * The page searched, or nil when it was released.
 */
@property (nonatomic, readonly, weak, nullable) CPDFPage *page;

/**
 * Begins a new search, ending the previous one.
 *
 * @discussion Results start at the character index given; -findPrevious can still return results before it.
 * Supported options are CPDFSearchCaseSensitive and CPDFSearchMatchWholeWord.
 * @param string The text to search for.
 * @param options The search options.
 * @param startCharacterIndex The index of the page character the search starts at; 0 for the beginning of the page.
 * @return YES if the search was begun; NO for an empty string, a page without text, while another search is active
 * on the page, or without the Viewer Search license.
 */
- (BOOL)beginSearchWithString:(NSString *)string options:(CPDFSearchOptions)options startCharacterIndex:(NSUInteger)startCharacterIndex;

/**
 * Returns the next result, or nil when there is none (no wrap-around) or no search is active.
 */
- (nullable CPDFSelection *)findNext;

/**
 * Returns the previous result, or nil when there is none (no wrap-around) or no search is active.
 */
- (nullable CPDFSelection *)findPrevious;

/**
 * Ends the search. -findNext and -findPrevious return nil until a new search is begun.
 */
- (void)close;

@end

NS_ASSUME_NONNULL_END

#endif

#if TARGET_OS_IPHONE

NS_ASSUME_NONNULL_BEGIN

@interface CPDFPage (ProgressiveRender)

/**
 * Begins a cancellable, time-sliced render of the page. Returns nil when the
 * options are missing, options.renderRect is empty, or the core library refuses
 * to create a session.
 *
 * Unlike the thumbnail methods of CPDFPage this one does not render anything by
 * itself — drive the returned session with -startRender / -continueRender and
 * read -currentImage between steps. See CPDFProgressiveRenderSession.h for the
 * threading rules.
 *
 * C++: pso::pdf::Page::StartProgressiveRender(pso::core::Bitmap, const ProgressiveRenderOptions&)
 * (pso/pdf/page.h:405-407).
 */
- (nullable CPDFProgressiveRenderSession *)startProgressiveRenderWithOptions:(CPDFProgressiveRenderOptions *)options;

@end

NS_ASSUME_NONNULL_END

#endif
