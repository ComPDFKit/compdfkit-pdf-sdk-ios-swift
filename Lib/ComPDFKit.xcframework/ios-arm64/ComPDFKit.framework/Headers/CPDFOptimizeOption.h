//
//  CPDFOptimizeOption.h
//  ComPDFKit
//
//  Copyright © 2014-2024 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

#import <ComPDFKit/CPDFKitPlatform.h>

@class CPDFDocument;

typedef NS_ENUM(int, CPDF_OPTIMIZE_FLAG) {
    CPDFOPTIMIZE_FLAG_RMNOTUSE = 1,                          // Whether to remove unused objects
    CPDFOPTIMIZE_FLAG_RMEPTOBJ = 1<<1,                       // Whether to remove empty objects
    CPDFOPTIMIZE_FLAG_RMSPEATTR = 1<<2,                      // Whether to remove special attributes
    CPDFOPTIMIZE_FLAG_RMEMBFONT = 1<<3,                      // Whether to remove embedded fonts
    CPDFOPTIMIZE_FLAG_RMINVALINK = 1<<4,                     // Whether to remove invalid links
    CPDFOPTIMIZE_FLAG_RMINVABK = 1<<5,                       // Whether to remove invalid bookmarks
    CPDFOPTIMIZE_FLAG_BCOMPRESSIMAGE = 1<<6,                 // Whether to compress images
    CPDFOPTIMIZE_FLAG_RMBK = 1<<7,                           // Whether to remove bookmarks
    CPDFOPTIMIZE_FLAG_RMANNOT = 1<<8,                        // Abandon all annotations
    CPDFOPTIMIZE_FLAG_RMFORM = 1<<9,                         // Abandon all forms
    CPDFOPTIMIZE_FLAG_RMMULMEDIA = 1<<10,                    // Abandon all multimedia
    CPDFOPTIMIZE_FLAG_RMDOCINFO = 1<<11,                     // Abandon document information
    CPDFOPTIMIZE_FLAG_RMMEDTADATA = 1<<12,                   // Abandon document metadata
    CPDFOPTIMIZE_FLAG_RMOBJDATA = 1<<13,                     // Abandon all object data
    CPDFOPTIMIZE_FLAG_RMFILEATTACHMENT = 1<<14,              // Abandon file attachments
    CPDFOPTIMIZE_FLAG_RMEXTERNCROSSREF = 1<<15,              // Abandon external cross-references
    CPDFOPTIMIZE_FLAG_RMOTHERAPPDATA = 1<<16,                // Abandon other application-specific data
    CPDFOPTIMIZE_FLAG_RMHIDERLAYER = 1<<17,                  // Abandon hidden layers
    CPDFOPTIMIZE_FLAG_MERGEVISIBLELAYER = 1<<18,             // Merge visible layers
    CPDFOPTIMIZE_FLAG_USEFLATE = 1<<19,                      // Use Flate encoding for unencoded streams
    CPDFOPTIMIZE_FLAG_FLAT_REPLACELZW = 1<<20,               // Replace LZW encoding with Flate encoding in streams
    CPDFOPTIMIZE_FLAG_RMUNUSEDTARGET = 1<<21,                // Abandon unused named targets
    CPDFOPTIMIZE_FLAG_OPTIMIZEPAGECONTENT = 1<<22,           // Optimize page content
    CPDFOPTIMIZE_FLAG_OPTIMIZEPDFFASTWEBVIEW = 1<<23,        // Optimize PDF for fast web viewing
    CPDFOPTIMIZE_FLAG_RMFORMCOMMITIMPORTRESETACTION = 1<<24, // Abandon all form submit, import, and reset actions
    CPDFOPTIMIZE_FLAG_RMJSACTION = 1<<25,                    // Abandon all JavaScript actions
    CPDFOPTIMIZE_FLAG_RMPAGETHUMBNAIL = 1<<26,               // Abandon embedded page thumbnails
    CPDFOPTIMIZE_FLAG_RMREPLACEIMAGE = 1<<27,                // Abandon replacement images
    CPDFOPTIMIZE_FLAG_RMLABEL = 1<<28,                       // Abandon document labels
    CPDFOPTIMIZE_FLAG_RMPRINTSETTINGS = 1<<29,               // Abandon print settings
    CPDFOPTIMIZE_FLAG_RMSEARCHINDEX = 1<<30,                 // Abandon search index
};

typedef NS_ENUM(uint8_t, CPDF_COMP_ALG) {
    CPDFCOMP_ALG_JPEG2000 = 1,
    CPDFCOMP_ALG_JPEG = 2,
    CPDFCOMP_ALG_JBIG2 = 3,
    CPDFCOMP_ALG_CCITT4 = 4,
    CPDFCOMP_ALG_CCITT3 = 5,
//    CPDFCOMP_ALG_ZIP 6 //no use
};

typedef struct _CPDFOptimizeImageOption {
    int uperPpi;
    int targetPpi;
    CPDF_COMP_ALG compAlg;
    int quality;
    int blockSize;
}CPDFOptimizeImageOption;

/**
 * Outcome of an in-place optimization, see -[CPDFOptimizeOption compress].
 */
typedef struct _CPDFOptimizeResult {
    BOOL succeeded;            // Whether the optimization completed.
    BOOL cancelled;            // Whether it stopped because isCanceled was set.
    NSInteger pagesProcessed;  // Number of pages processed before it finished or stopped.
}CPDFOptimizeResult;


extern NSNotificationName const CPDFDocumentOptimizeProgressDidUpdateNotification;
extern NSString * const CPDFOptimizeProgressPageIndexKey;

extern NSString * const CPDFOptimizeCOLImageOptionKey;
extern NSString * const CPDFOptimizeGRAImageOptionKey;
extern NSString * const CPDFOptimizeMONImageOptionKey;

extern NSString * const CPDFOptimizeFlagKey;

@interface CPDFOptimizeOption : NSObject

#pragma mark - Accessors

/**
 * Returns the document with which the outline is associated.
 */
@property (nonatomic,readonly,weak)  CPDFDocument *document;

/**
 * Image Option
 *
 * @discussion The getter returns the option currently in effect, including the
 * defaults applied when the receiver is created (JPEG 2000, 225 / 150 ppi, quality 40).
 */
@property (nonatomic,readwrite) CPDFOptimizeImageOption col_imageOption;

/**
 * Image options for grayscale and monochrome images.
 *
 * @discussion The getters return the options currently in effect. Until set, these are
 * the core defaults: grayscale uses the same values as color, monochrome uses
 * JBIG2 at 450 / 300 ppi. Setting imageQuality also updates their quality.
 */
@property (nonatomic,readwrite) CPDFOptimizeImageOption gra_imageOption;
@property (nonatomic,readwrite) CPDFOptimizeImageOption mon_imageOption;

/**
 * Image Quality
 */
@property (nonatomic,readwrite) float imageQuality;

/**
 * Optimize Flag
 */
@property (nonatomic,readwrite) CPDF_OPTIMIZE_FLAG optimizeflag;

/**
 * Cancel flag for the run in progress.
 *
 * Set it to YES while a run is in progress (e.g. from another thread) to
 * cancel that run. It is reset to NO whenever -startCompress or
 * -optimizeAndSaveAsCopyWithPath:stepsMicroseconds:saveMicroseconds: starts a
 * new run, so a value set before the run starts has no effect, and the same
 * option object can be reused after a cancelled run.
 */
@property (nonatomic,readwrite) BOOL isCanceled;

/**
 * ICC profile data used for the RGB/CMYK color-space conversion applied
 * during optimization.
 *
 * nil (the default) disables the conversion entirely; so does an empty
 * NSData.
 *
 * The core library borrows the buffer and does not own or copy it, so the
 * receiver keeps an immutable copy of the data alive for as long as the
 * option object lives. The property is `copy`
 * rather than `strong` so that handing in an NSMutableData and mutating it
 * afterwards cannot leave the core library holding a stale pointer.
 */
@property (nonatomic,copy) NSData *iccProfileData;

/**
 * Direction of the color-space conversion. YES (the default) converts
 * RGB to CMYK, NO converts CMYK to RGB.
 *
 * Only takes effect while iccProfileData is non-nil and non-empty.
 */
@property (nonatomic,readwrite) BOOL rgbToCMYK;


- (instancetype)initWithDocument:(CPDFDocument *)document;

/**
 * Start Progress Monitor
 */
- (void)startProgressMonitor;

/**
 * Optimizes the document in place. Starts a new run and resets isCanceled to
 * NO first. If the run is cancelled, isCanceled is still YES on return; check
 * it and skip -saveAsCopyWithPath: in that case.
 */
- (void)startCompress;

/**
 * Optimizes the document in place, like -startCompress, and reports the outcome.
 *
 * @discussion Use the result to tell a cancelled run (isCanceled was set while it ran)
 * from a failed one. Follow with -saveAsCopyWithPath:
 * to write the optimized document.
 *
 * @return The outcome. All fields are NO / 0 if the document is not loaded.
 */
- (CPDFOptimizeResult)compress;

/**
 * Writes the document optimized by -startCompress to `path`. Does not reset
 * isCanceled: when it is YES (the -startCompress run was cancelled), this
 * method writes nothing and returns NO.
 */
- (BOOL)saveAsCopyWithPath:(NSString *)path;

/**
 * Optimizes the document and writes the compressed result to `path` in a
 * single call, reporting how long each phase took.
 *
 * Note this is NOT a variant of -saveAsCopyWithPath:. That method only
 * serializes a document that -startCompress has already optimized in place,
 * whereas this one performs the optimization itself. Do not call
 * -startCompress beforehand, or the document is optimized twice — images
 * would be recompressed a second time and lose quality.
 *
 * @param path              Destination file path.
 * @param stepsMicroseconds On return, microseconds spent in the optimization
 *                          steps. Pass NULL if not needed.
 * @param saveMicroseconds  On return, microseconds spent serializing the
 *                          compressed output. Pass NULL if not needed.
 * @return YES on success; NO if the run was cancelled through isCanceled,
 *         which this method resets to NO when it starts.
 *
 * @note This is the only variant that reports timings; -saveAsCopyWithPath:
 * cannot report them at all.
 */
- (BOOL)optimizeAndSaveAsCopyWithPath:(NSString *)path
                    stepsMicroseconds:(int64_t *)stepsMicroseconds
                     saveMicroseconds:(int64_t *)saveMicroseconds;

@end

#pragma mark - Compress (MRC)

/**
 * Supplies the text or photo regions of one page to the MRC compressor.
 *
 * @param pageIndex Zero-based page index.
 * @return The regions as NSValue-wrapped CGRects (NSRect on macOS) in PDF page coordinates, in points, with the
 * origin at the lower-left corner of the page and y growing upwards. Return an empty array when the page has no
 * such regions, or nil when you have no data for the page (the page is then compressed as if no provider were set).
 * Entries that are not CGRect values, or are null, empty or non-finite, are skipped.
 */
typedef NSArray<NSValue *> * _Nullable (^CPDFMrcRegionProvider)(NSUInteger pageIndex);

/**
 * Mixed Raster Content (MRC) settings used by -[CPDFDocument compressToURL:params:result:error:].
 *
 * MRC splits full-page scanned images into a high-resolution bilevel text mask plus low-resolution
 * background / foreground color layers, which shrinks scanned documents considerably. The core
 * applies it page by page only where it is profitable and passes its quality checks.
 *
 * The default values equal the core defaults of a compress-only pass:
 * enabled = YES, backgroundPPI = 150, foregroundPPI = 75, maskPPI = 300,
 * backgroundQuality = 50, photoQuality = 30.
 *
 * @note MRC admits a document only as a whole: every page must be a scanned image, optionally with
 * invisible OCR text. Native and mixed documents (for example a born-digital cover page in front of
 * scans) skip MRC and get ordinary image compression, so the output equals the one with MRC disabled
 * and visible text is not affected. For admitted scanned documents the core also hollows the glyph
 * programs of embedded TrueType fonts (their only text is invisible OCR text); the extracted text
 * stays intact. Keeping MRC enabled is safe for any input.
 */
@interface CPDFMrcOptions : NSObject <NSCopying>

/**
 * Whether MRC layer separation is applied to full-page scanned images. Default YES.
 *
 * Only scanned documents are affected; see the class note.
 */
@property (nonatomic,assign) BOOL enabled;

/**
 * Resolution (ppi) of the background color layer. Must be greater than 0. Default 150.
 */
@property (nonatomic,assign) NSUInteger backgroundPPI;

/**
 * Resolution (ppi) of the foreground color layer. Must be greater than 0. Default 75.
 */
@property (nonatomic,assign) NSUInteger foregroundPPI;

/**
 * Upper resolution (ppi) of the bilevel text mask. The mask keeps the source resolution capped at
 * this value and is never upsampled. Must be greater than 0. Default 300.
 */
@property (nonatomic,assign) NSUInteger maskPPI;

/**
 * Quality score of the color layers, 1...100. Default 50.
 */
@property (nonatomic,assign) float backgroundQuality;

/**
 * JPEG quality of the continuous-tone (photo) regions extracted from a page, 0...100.
 * 0 means "use the quality of the image options of the image's category". Default 30.
 */
@property (nonatomic,assign) float photoQuality;

/**
 * Text regions found by the host's own OCR or layout analysis. Default nil.
 *
 * The boxes become a spatial prior for the text mask: they tell the segmenter where to look, while the pixels
 * still decide what is text. The built-in text detection never runs, so no recognition model is needed.
 * The core validates each page's set: boxes are clipped to the page or dropped, and a set covering more than 60%
 * of the page or holding more than 1000 boxes is rejected as a whole (the page then runs without a prior).
 *
 * The core only asks for pages it treats as MRC candidates (full-page scanned images), so a document without
 * such pages never calls the block.
 *
 * @warning The block runs synchronously inside -[CPDFDocument compressToURL:params:result:error:], on the core's
 * compression threads, which may include the thread that called compressToURL (for example the main thread).
 * It may run concurrently for different pages and more than once for the same page. It must be thread-safe,
 * return the same answer for the same page, and be fast. It must not call any ComPDFKit API (on any
 * document): compressToURL holds the SDK's engine lock while the core calls the block, so an SDK call from
 * a core worker thread waits forever. It must not synchronously wait for the calling thread or the main
 * queue either (that deadlocks).
 * The block is copied and kept alive until compressToURL returns.
 */
@property (nonatomic,copy) CPDFMrcRegionProvider _Nullable textRegionProvider;

/**
 * Photo (continuous-tone) regions found by the host's own layout analysis. Default nil.
 *
 * The boxes are authoritative: their content goes to the photo layer. At most 16 boxes per page are used,
 * largest by area first. Same threading rules and coordinate space as textRegionProvider.
 */
@property (nonatomic,copy) CPDFMrcRegionProvider _Nullable photoRegionProvider;

@end

/**
 * Parameters of -[CPDFDocument compressToURL:params:result:error:].
 *
 * -init (and +defaultParams) returns the core defaults of a compress-only pass:
 * - colorImageOption / grayImageOption: {uperPpi 225, targetPpi 150, CPDFCOMP_ALG_JPEG2000, quality 45, blockSize 256}
 * - monoImageOption: {uperPpi 450, targetPpi 300, CPDFCOMP_ALG_JBIG2, quality 40, blockSize 256}
 * - mrcOptions: see CPDFMrcOptions (enabled by default)
 * - packObjectStreams, flateUncompressedStreams, keepOriginalWhenLarger: YES
 *
 * Images whose resolution exceeds uperPpi are downsampled to targetPpi and recompressed with
 * compAlg at quality (0...100). blockSize is used by the JPEG 2000 encoder.
 */
@interface CPDFCompressParams : NSObject <NSCopying>

/**
 * Returns a new instance with the default values (same as -init).
 */
+ (instancetype)defaultParams;

/**
 * Image options for color images.
 */
@property (nonatomic,assign) CPDFOptimizeImageOption colorImageOption;

/**
 * Image options for grayscale images.
 */
@property (nonatomic,assign) CPDFOptimizeImageOption grayImageOption;

/**
 * Image options for monochrome (bilevel) images.
 */
@property (nonatomic,assign) CPDFOptimizeImageOption monoImageOption;

/**
 * MRC settings. Setting nil restores the default CPDFMrcOptions. The value is copied.
 *
 * MRC is enabled by default and only applies to fully scanned documents; see CPDFMrcOptions.
 */
@property (nonatomic,copy) CPDFMrcOptions *mrcOptions;

/**
 * Whether top-level objects are packed into object streams. Default YES.
 */
@property (nonatomic,assign) BOOL packObjectStreams;

/**
 * Whether uncompressed streams are compressed with Flate. Default YES.
 */
@property (nonatomic,assign) BOOL flateUncompressedStreams;

/**
 * When the compressed output is not smaller than its input, write the input instead. Default YES.
 *
 * -[CPDFDocument compressToURL:params:result:error:] compresses a full save of the document's current
 * content (unsaved changes included), so that full save is the input compared and written here, not
 * the file the document was opened from. Whether it happened is reported by CPDFCompressResult.keptOriginal.
 */
@property (nonatomic,assign) BOOL keepOriginalWhenLarger;

@end

/// A one-way, thread-safe cancellation request for a compression operation.
/// Use a new token for each operation.
@interface CPDFCompressCancellationToken : NSObject
- (void)cancel;
@property (atomic,readonly,getter=isCancelled) BOOL cancelled;
@end

/**
 * Outcome details of CPDFDocument's compressToURL methods.
 */
@interface CPDFCompressResult : NSObject

/**
 * Number of pages processed by the compressor.
 */
@property (nonatomic,readonly) NSInteger pagesProcessed;

/**
 * YES if the output is a byte copy of the compressor input because the compressed output was not
 * smaller (see CPDFCompressParams.keepOriginalWhenLarger).
 */
@property (nonatomic,readonly) BOOL keptOriginal;

/**
 * YES if some internal MRC tuning settings were invalid and the core used its defaults instead.
 */
@property (nonatomic,readonly) BOOL mrcOptionsAdjusted;

/**
 * YES if cancellation was observed before the compressed output was published.
 */
@property (nonatomic,readonly) BOOL cancelled;

@end
