//
//  CPDFDocument+Catalog.h
//  ComPDFKit
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import "CPDFDocument.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, CPDFCatalogPageMode) {
    CPDFCatalogPageModeUseNone = 0,
    CPDFCatalogPageModeUseOutlines,
    CPDFCatalogPageModeUseThumbs,
    CPDFCatalogPageModeFullScreen,
    CPDFCatalogPageModeUseOC,
    CPDFCatalogPageModeUseAttachments,
};

typedef NS_ENUM(NSInteger, CPDFCatalogPageLayout) {
    CPDFCatalogPageLayoutSinglePage = 0,
    CPDFCatalogPageLayoutOneColumn,
    CPDFCatalogPageLayoutTwoColumnLeft,
    CPDFCatalogPageLayoutTwoColumnRight,
    CPDFCatalogPageLayoutTwoPageLeft,
    CPDFCatalogPageLayoutTwoPageRight,
};

typedef NS_ENUM(NSInteger, CPDFCatalogReadingDirection) {
    CPDFCatalogReadingDirectionL2R = 0,
    CPDFCatalogReadingDirectionR2L,
};

typedef NS_ENUM(NSInteger, CPDFCatalogPageBoundary) {
    CPDFCatalogPageBoundaryNotSet = 0,
    CPDFCatalogPageBoundaryMediaBox,
    CPDFCatalogPageBoundaryCropBox,
    CPDFCatalogPageBoundaryBleedBox,
    CPDFCatalogPageBoundaryTrimBox,
    CPDFCatalogPageBoundaryArtBox,
};

typedef NS_ENUM(NSInteger, CPDFCatalogPrintScaling) {
    CPDFCatalogPrintScalingAppDefault = 0,
    CPDFCatalogPrintScalingNone,
};

typedef NS_ENUM(NSInteger, CPDFCatalogDuplexMode) {
    CPDFCatalogDuplexModeNotSet = 0,
    CPDFCatalogDuplexModeSimplex,
    CPDFCatalogDuplexModeFlipShortEdge,
    CPDFCatalogDuplexModeFlipLongEdge,
};

/// An inclusive, zero-based range of pages to print.
@interface CPDFPrintPageRange : NSObject
@property (nonatomic, readonly) NSInteger firstPageIndex;
@property (nonatomic, readonly) NSInteger lastPageIndex;
- (instancetype)initWithFirstPageIndex:(NSInteger)firstPageIndex
                         lastPageIndex:(NSInteger)lastPageIndex NS_DESIGNATED_INITIALIZER;
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
@end

/// Snapshot of the modeled /ViewerPreferences keys. New instances use PDF defaults.
@interface CPDFReaderPreferences : NSObject
@property (nonatomic) BOOL hideToolbar;
@property (nonatomic) BOOL hideMenubar;
@property (nonatomic) BOOL hideWindowUI;
@property (nonatomic) BOOL fitWindow;
@property (nonatomic) BOOL centerWindow;
@property (nonatomic) BOOL displayDocTitle;
/// Only UseNone, UseOutlines, UseThumbs and UseOC are valid.
@property (nonatomic) CPDFCatalogPageMode nonFullScreenPageMode;
@property (nonatomic) CPDFCatalogReadingDirection direction;
@property (nonatomic) CPDFCatalogPageBoundary viewArea;
@property (nonatomic) CPDFCatalogPageBoundary viewClip;
@property (nonatomic) CPDFCatalogPageBoundary printArea;
@property (nonatomic) CPDFCatalogPageBoundary printClip;
@property (nonatomic) CPDFCatalogPrintScaling printScaling;
@property (nonatomic) CPDFCatalogDuplexMode duplex;
/// nil removes the key; @NO is an explicit false.
@property (nonatomic, copy, nullable) NSNumber *pickTrayByPDFSize;
/// In-document ranges in array order, with firstPageIndex <= lastPageIndex for each range.
/// An empty array removes the key.
@property (nonatomic, copy) NSArray<CPDFPrintPageRange *> *printPageRanges;
/// 1–5 copies, or 0 to remove the key.
@property (nonatomic) NSInteger numCopies;
@end

typedef NS_ENUM(NSInteger, CPDFViewDestinationFit) {
    CPDFViewDestinationFitXYZ = 0,
    CPDFViewDestinationFitFit,
    CPDFViewDestinationFitFitH,
    CPDFViewDestinationFitFitV,
    CPDFViewDestinationFitFitR,
    CPDFViewDestinationFitFitB,
    CPDFViewDestinationFitFitBH,
    CPDFViewDestinationFitFitBV,
};

/// An explicit intra-document destination in the page's native PDF user space.
/// Irrelevant parameters are ignored. For XYZ, FitH/FitBH and FitV/FitBV,
/// nil in an applicable parameter means keep the current value. FitR requires
/// all four coordinates and a positive-width, positive-height rectangle.
@interface CPDFViewDestination : NSObject
@property (nonatomic, readonly) NSInteger pageIndex;
@property (nonatomic, readonly) CPDFViewDestinationFit fit;
@property (nonatomic, copy, nullable) NSNumber *left;
@property (nonatomic, copy, nullable) NSNumber *top;
@property (nonatomic, copy, nullable) NSNumber *right;
@property (nonatomic, copy, nullable) NSNumber *bottom;
/// XYZ only. Both nil and zero mean keep the current zoom, and are distinct values.
@property (nonatomic, copy, nullable) NSNumber *zoom;
- (instancetype)initWithPageIndex:(NSInteger)pageIndex fit:(CPDFViewDestinationFit)fit NS_DESIGNATED_INITIALIZER;
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
@end

typedef NS_ENUM(NSInteger, CPDFPageLabelStyle) {
    CPDFPageLabelStyleNone = 0, // Prefix only.
    CPDFPageLabelStyleDecimal,
    CPDFPageLabelStyleUpperRoman,
    CPDFPageLabelStyleLowerRoman,
    CPDFPageLabelStyleUpperLetters,
    CPDFPageLabelStyleLowerLetters,
};

/// Applies from startPageIndex (zero-based) up to the next range.
@interface CPDFPageLabelRange : NSObject
@property (nonatomic, readonly) NSInteger startPageIndex;
@property (nonatomic, readonly) CPDFPageLabelStyle style;
@property (nonatomic, readonly, copy) NSString *prefix;
@property (nonatomic, readonly) NSInteger firstNumber; // At least 1.
- (instancetype)initWithStartPageIndex:(NSInteger)startPageIndex
                                style:(CPDFPageLabelStyle)style
                               prefix:(NSString *)prefix
                          firstNumber:(NSInteger)firstNumber NS_DESIGNATED_INITIALIZER;
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
@end

/// Catalog mutations require the Editor Info license and an unlocked document
/// with permission to make document changes.
/// Invalid inputs or a failed write return NO.
@interface CPDFDocument (Catalog)
/// Sets the requested output version (1.0–1.7 or 2.0). The existing majorVersion
/// and minorVersion accessors report it immediately. Full saves rewrite the
/// header; incremental saves can only promote it via the catalog /Version.
- (BOOL)setPDFVersionWithMajor:(NSInteger)major minor:(NSInteger)minor;

- (CPDFCatalogPageMode)pageMode;
- (BOOL)setPageMode:(CPDFCatalogPageMode)pageMode;
- (CPDFCatalogPageLayout)pageLayout;
- (BOOL)setPageLayout:(CPDFCatalogPageLayout)pageLayout;

/// Edits to the returned snapshot do not change the document until it is set.
- (CPDFReaderPreferences *)readerPreferences;
/// Replaces modeled keys, removes default values and preserves unmodeled keys.
- (BOOL)setReaderPreferences:(CPDFReaderPreferences *)preferences;

- (nullable CPDFViewDestination *)openDestination;
- (BOOL)setOpenDestination:(CPDFViewDestination *)destination;
/// Reads or stores /OpenAction JavaScript as opaque text. These accessors do not execute it.
/// Returns nil when no nonempty JavaScript text is present. Setting requires nonempty text
/// without embedded NUL. Use removeOpenAction to remove it.
- (nullable NSString *)openJavaScript;
- (BOOL)setOpenJavaScript:(NSString *)script;
- (BOOL)removeOpenAction;

- (NSArray<NSString *> *)namedDestinationNames;
- (nullable CPDFViewDestination *)namedDestinationForName:(NSString *)name;
/// Adds or replaces the named destination. The name must not be empty.
- (BOOL)setNamedDestination:(CPDFViewDestination *)destination forName:(NSString *)name;
- (BOOL)removeNamedDestinationForName:(NSString *)name;

/// Enumerates the exact destination key bytes, including keys that are not valid UTF-8.
- (NSArray<NSData *> *)namedDestinationNameData;
/// Looks up the exact bytes without text conversion. Returns nil for an absent key
/// or an invalid key (empty, containing NUL, or not NSData).
- (nullable CPDFViewDestination *)namedDestinationForNameData:(NSData *)name;
/// Removes the exact byte key. Returns NO if absent, invalid, or not permitted.
- (BOOL)removeNamedDestinationForNameData:(NSData *)name;

- (NSArray<CPDFPageLabelRange *> *)pageLabelRanges;
/// Replaces all ranges (duplicate starts are invalid); an empty array removes /PageLabels.
/// A nonempty set without a range at index 0 gets a default decimal range starting at 1.
- (BOOL)setPageLabelRanges:(NSArray<CPDFPageLabelRange *> *)ranges;
/// Adds or replaces the range at its start page, with the same default range rule.
- (BOOL)setPageLabelRange:(CPDFPageLabelRange *)range;
/// Returns the rendered label, or nil when the page is invalid or labels are absent.
- (nullable NSString *)pageLabelTextAtIndex:(NSInteger)pageIndex;
@end

NS_ASSUME_NONNULL_END
