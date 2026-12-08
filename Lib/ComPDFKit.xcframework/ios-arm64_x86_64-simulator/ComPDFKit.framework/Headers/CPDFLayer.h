//
//  CPDFLayer.h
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

@class CPDFPage;
@class CPDFLayer;

/**
 * State of an optional content group (layer) for a given usage.
 */
typedef NS_ENUM(NSInteger, CPDFLayerUsageState) {
    CPDFLayerUsageStateOn = 0,
    CPDFLayerUsageStateOff,
    CPDFLayerUsageStateUnchanged,
    CPDFLayerUsageStateUndefined
};

/**
 * Usage category of an optional content group (the /Usage dictionary).
 */
typedef NS_ENUM(NSInteger, CPDFLayerUsageType) {
    CPDFLayerUsageTypeView = 0,
    CPDFLayerUsageTypeDesign,
    CPDFLayerUsageTypePrint,
    CPDFLayerUsageTypeExport,
    CPDFLayerUsageTypeZoom
};

/**
 * Type of optional-content entry represented by a layer node.
 */
typedef NS_ENUM(NSInteger, CPDFLayerContentType) {
    /** Optional Content Group. */
    CPDFLayerContentTypeGroup = 0,
    /** Optional Content Membership Dictionary. */
    CPDFLayerContentTypeMembership,
    /** Not an optional content entry (for example a label-only node). */
    CPDFLayerContentTypeNone
};

/**
 * The optional-content (layer) tree of a document.
 *
 * @discussion Obtain it with -[CPDFDocument layerTree]. The tree keeps its document alive; CPDFLayer objects only keep a weak
 * reference to the tree and become invalid (isValid returns NO, every accessor returns a default value) once the tree is released
 * or once the layer is removed from the tree. Keep a reference to the tree for as long as you use its layers.
 * Each call to -[CPDFDocument layerTree] loads a new tree; do not modify the same document through two trees at the same time.
 */
@interface CPDFLayerTree : NSObject

/**
 * The document the tree belongs to.
 */
@property (nonatomic, readonly, nullable) CPDFDocument *document;

/**
 * Returns YES if the document has no layers.
 */
@property (nonatomic, readonly) BOOL isEmpty;

/**
 * The root node of the tree. Its children are the top-level layers. The root itself is not a layer.
 */
@property (nonatomic, readonly, nullable) CPDFLayer *rootLayer;

/**
 * The base state of the default configuration (/D /BaseState).
 */
- (CPDFLayerUsageState)baseState;
- (BOOL)setBaseState:(CPDFLayerUsageState)baseState;

@end

/**
 * A node of a document's layer tree. A node either represents an optional content group (hasLayer is YES)
 * or is a label that only groups its children.
 */
@interface CPDFLayer : NSObject

/**
 * The tree that owns the layer. nil once the tree has been released.
 */
@property (nonatomic, readonly, weak, nullable) CPDFLayerTree *tree;

/**
 * Returns NO once the owning tree has been released or the layer has been removed from the tree.
 */
@property (nonatomic, readonly) BOOL isValid;

/**
 * The name shown for the layer.
 */
- (NSString *_Nullable)name;
- (BOOL)setName:(NSString *_Nonnull)name;
// Known issue (PSO-IF-29): when a label array directly follows an OCG in /Order, the tree shows the label text as that OCG's name and saving writes it back into the OCG /Name (data changed even without edits). Internal only until the core is fixed; re-verify against Acrobat after the core update.

/**
 * Returns YES if the node represents an optional content group; NO for label-only nodes.
 */
@property (nonatomic, readonly) BOOL hasLayer;

/**
 * The type of optional-content entry.
 */
@property (nonatomic, readonly) CPDFLayerContentType contentType;

#pragma mark - Children

@property (nonatomic, readonly) NSUInteger numberOfChildren;

- (CPDFLayer *_Nullable)childAtIndex:(NSUInteger)index;

/**
 * Inserts a new child node.
 *
 * @param index Position among the children. Values greater than numberOfChildren append the node.
 * @param name The name of the new node.
 * @param hasLayer YES to create an optional content group, NO to create a label-only node.
 */
- (CPDFLayer *_Nullable)insertChildAtIndex:(NSUInteger)index name:(NSString *_Nonnull)name hasLayer:(BOOL)hasLayer;
// Known issue (PSO-IF-27): with hasLayer YES the new group is written to /Order but not registered in /OCProperties /OCGs, so Acrobat does not list it (SDK reopen reads it back). Internal only until the core is fixed; re-verify against Acrobat after the core update.

/**
 * Removes a child node and its subtree. CPDFLayer objects of the removed subtree become invalid.
 *
 * @discussion Label-only nodes (hasLayer NO) cannot be removed: the call returns NO without changing the tree, because the core crashes on them.
 */
- (BOOL)removeChildAtIndex:(NSUInteger)index;
// Known issue (PSO-IF-28): the core crashes (EXC_BAD_ACCESS in LayerNode::RemoveChild) when the child is a label-only node; the wrapper refuses to remove such nodes. Removed groups also stay in /OCGs. Internal only until the core is fixed; re-verify against Acrobat after the core update.

#pragma mark - State

/**
 * Whether the layer is visible in the document's default view configuration.
 *
 * @discussion The setter writes the default state of the layer (/D /ON or /OFF) into the document, so it is saved with the document.
 */
- (BOOL)isVisible;
- (BOOL)setVisible:(BOOL)visible;

/**
 * Whether the layer is locked (/D /Locked). Viewers such as Adobe Acrobat do not let users change the visibility of locked layers.
 */
- (BOOL)isLocked;
- (BOOL)setLocked:(BOOL)locked;

/**
 * Returns YES if the layer is used on the given page.
 */
- (BOOL)isInPage:(CPDFPage *_Nonnull)page;

/**
 * Returns YES if the layer's /Intent contains the given intent (for example "View" or "Design").
 */
- (BOOL)hasIntent:(NSString *_Nonnull)intent;

#pragma mark - Usage

/**
 * View usage (/Usage /View /ViewState).
 */
- (CPDFLayerUsageState)viewUsage;
- (BOOL)setViewUsage:(CPDFLayerUsageState)state;
// Known issue (PSO-IF-26): the core gives /Usage /View /ViewState priority over the default state when computing visibility, while Acrobat ignores it without an /AS auto-state entry. Internal only until the core is fixed; re-verify against Acrobat after the core update.

/**
 * Export usage (/Usage /Export /ExportState).
 */
- (CPDFLayerUsageState)exportUsage;
- (BOOL)setExportUsage:(CPDFLayerUsageState)state;

/**
 * Print usage (/Usage /Print). subtype is the kind of content (for example "Watermark"); it may be nil.
 */
- (CPDFLayerUsageState)printUsageState;
- (NSString *_Nullable)printUsageSubtype;
- (BOOL)setPrintUsageState:(CPDFLayerUsageState)state subtype:(NSString *_Nullable)subtype;

/**
 * Zoom usage (/Usage /Zoom): the layer is visible between minZoom and maxZoom magnification factors.
 */
- (CGFloat)minZoom;
- (CGFloat)maxZoom;
- (BOOL)setZoomUsageWithMinZoom:(CGFloat)minZoom maxZoom:(CGFloat)maxZoom;

/**
 * Removes the given usage entry from the layer.
 */
- (BOOL)removeUsage:(CPDFLayerUsageType)usageType;

@end

@interface CPDFDocument (Layer)

/**
 * Loads the layer (optional content) tree of the document.
 *
 * @discussion Returns nil if the license does not allow layers or the tree cannot be loaded. Each call returns a new tree object.
 */
- (CPDFLayerTree *_Nullable)layerTree;

@end
