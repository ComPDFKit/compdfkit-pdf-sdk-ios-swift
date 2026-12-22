//
//  CPDFProgressiveRenderSession.h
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

@class CPDFPage;

/**
 * Progress of a time-sliced page render.
 *
 * C++: pso::pdf::ProgressiveRenderStatus (pso/pdf/progressive_render_session.h:15-20).
 * The ordering matches the C++ enum one-to-one.
 */
typedef NS_ENUM(NSInteger, CPDFProgressiveRenderStatus) {
    /** The session exists but -startRender has not been called yet. */
    CPDFProgressiveRenderStatusReady = 0,
    /** Work remains; call -continueRender again. */
    CPDFProgressiveRenderStatusToBeContinued,
    /** The page finished rendering. */
    CPDFProgressiveRenderStatusDone,
    /** The render failed and cannot be resumed. */
    CPDFProgressiveRenderStatusFailed,
};

/**
 * Inputs for a progressive render.
 *
 * C++: pso::pdf::ProgressiveRenderOptions (pso/pdf/progressive_render_session.h:22-38).
 */
@interface CPDFProgressiveRenderOptions : NSObject

/**
 * Where the page is drawn inside the session bitmap, in pixels. The origin maps
 * to start_x / start_y and the size maps to size_x / size_y
 * (progressive_render_session.h:23-26); the page is scaled to fill the size.
 *
 * The session bitmap is sized from the width and height. Defaults to
 * CGRectZero, for which no session is created — always set it.
 */
@property (nonatomic,assign) CGRect renderRect;

/**
 * Page rotation in quarter turns: 0, 1, 2 or 3.
 *
 * C++: ProgressiveRenderOptions::rotation (progressive_render_session.h:27).
 */
@property (nonatomic,assign) NSInteger rotation;

/**
 * Compatibility switch. Setting it controls both annotations and form widgets.
 * Reading it returns the annotation flag. The default is NO.
 */
@property (nonatomic,assign) BOOL isDrawAnnot;

/** Draw ordinary annotations independently of form widgets. Default NO. */
@property (nonatomic,assign) BOOL drawAnnotations;

/** Draw interactive form widgets independently of ordinary annotations. Default NO. */
@property (nonatomic,assign) BOOL drawFormWidgets;

/**
 * Render in dark mode — grayscale plus night mode, on a black background.
 * Default NO. Matches the behaviour of -renderPageOfRect:pageDrawRectOptions:.
 */
@property (nonatomic,assign) BOOL isDrawDrakMode;

/**
 * Colour the bitmap is cleared to before drawing. nil (the default) means
 * opaque white. Ignored while isDrawDrakMode is YES.
 *
 * C++: ProgressiveRenderOptions::background_color
 * (progressive_render_session.h:30).
 */
@property (nonatomic,retain,nullable) CPDFKitPlatformColor *backgroundColor;

/**
 * Per-step budget in milliseconds. Defaults to 8, matching the C++ default
 * (progressive_render_session.h:31). 0 asks the core to run each step to
 * completion without yielding.
 */
@property (nonatomic,assign) NSInteger timeSliceMilliseconds;

@end

/**
 * A cancellable, time-sliced render of a single page.
 *
 * Drive it by calling -startRender once and then -continueRender for as long as
 * the returned status is CPDFProgressiveRenderStatusToBeContinued, reading
 * -currentImage in between to show an intermediate frame.
 *
 * THREADING: a session must be driven serially. Never call -continueRender from
 * two threads at once, and never run two sessions against the same CPDFPage
 * concurrently. Each call serializes against the rest of the library on the
 * shared task queue, so a step blocks the calling thread for roughly
 * timeSliceMilliseconds.
 *
 * C++: pso::pdf::ProgressiveRenderSession (pso/pdf/progressive_render_session.h:40-77).
 */
@interface CPDFProgressiveRenderSession : NSObject

/**
 * Starts a progressive render of `page`. Returns nil when the page cannot be
 * rendered, options.renderRect has no width or height, or the core library
 * refuses to create a session.
 *
 * Only one session can be active per page at a time: this also returns nil
 * while another CPDFProgressiveRenderSession (on this or any other CPDFPage
 * wrapping the same underlying page) has not yet been closed. -close the
 * previous session, or let it finish, before starting a new one.
 *
 * The SDK cancels an active session itself when the page is edited or closed
 * (for example page data reloads, opening a page canvas on it, page
 * insertion, removal, moving or import, and closing the document). A cancelled
 * session behaves as if -close had been called: its bitmap is released,
 * -currentImage returns nil, isClosed is YES, and further -startRender /
 * -continueRender calls return CPDFProgressiveRenderStatusFailed. Create a new
 * session to render the page again.
 *
 * The receiver keeps `page` alive for as long as it lives, because the C++
 * session holds a bare pointer to the underlying page.
 *
 * C++: pso::pdf::Page::StartProgressiveRender(pso::core::Bitmap, const ProgressiveRenderOptions&)
 * (pso/pdf/page.h:405-407).
 */
- (nullable instancetype)initWithPage:(nonnull CPDFPage *)page options:(nonnull CPDFProgressiveRenderOptions *)options;

- (nonnull instancetype)init NS_UNAVAILABLE;

/** The page being rendered. */
@property (nonatomic,readonly,nonnull) CPDFPage *page;

/**
 * Status of the most recent step.
 *
 * C++: ProgressiveRenderSession::GetStatus() (progressive_render_session.h:51).
 */
@property (nonatomic,readonly) CPDFProgressiveRenderStatus status;

/**
 * Whether the session has been closed and can no longer be advanced.
 *
 * C++: ProgressiveRenderSession::IsClosed() (progressive_render_session.h:53).
 */
@property (nonatomic,readonly,getter=isClosed) BOOL closed;

/**
 * Runs the first step. Valid once per session; calling it again returns the
 * current status without doing any work.
 *
 * C++: ProgressiveRenderSession::Start() (progressive_render_session.h:47).
 */
- (CPDFProgressiveRenderStatus)startRender;

/**
 * Advances by one time slice. Only meaningful while the status is
 * CPDFProgressiveRenderStatusToBeContinued.
 *
 * C++: ProgressiveRenderSession::Continue() (progressive_render_session.h:48).
 */
- (CPDFProgressiveRenderStatus)continueRender;

/**
 * Cancels the render and releases the session bitmap. Idempotent, and also
 * called from -dealloc. -currentImage returns nil afterwards.
 *
 * C++: ProgressiveRenderSession::Close() (progressive_render_session.h:49).
 */
- (void)close;

/**
 * Snapshot of the bitmap rendered so far, or nil once -close has been called.
 *
 * While the status is CPDFProgressiveRenderStatusToBeContinued this is an
 * intermediate frame — fine to show as a preview, not to save as final output.
 * Form and widget appearances are drawn only after the page content completes,
 * so they appear late.
 *
 * Each call copies the pixels out of the session bitmap, so it is safe to keep
 * the returned image after the next -continueRender.
 *
 * After a step returns CPDFProgressiveRenderStatusDone this still returns the
 * finished page, even though the engine has closed the session by then
 * (isClosed is YES). The pixels come from a bitmap this object lends to the
 * session (C++: Page::StartProgressiveRender(bitmap, options), page.h:405-407)
 * rather than from ProgressiveRenderSession::GetBitmap().
 *
 * Returns nil after -close, and after the SDK cancels the session because the
 * page was edited or closed (see -initWithPage:options:); the bitmap has been
 * released by then.
 */
- (nullable CPDFKitPlatformImage *)currentImage;

@end
