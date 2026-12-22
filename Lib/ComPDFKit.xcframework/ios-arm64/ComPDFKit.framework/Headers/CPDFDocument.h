//
//  CPDFDocument.h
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
#import "CPDFOptimizeOption.h"
#import "CPDFDocumentMemoryDistribution.h"
#import "CPDFDeferredSignSession.h"
#import "CPDFTSAClient.h"

extern NSNotificationName const CPDFDocumentDidUnlockNotification;

extern NSNotificationName const CPDFDocumentPageCountChangedNotification;

extern NSNotificationName const CPDFDocumentPageDataDidChangeNotification;

extern NSNotificationName const CPDFDocumentWatermarkDidChangeNotification;

extern NSErrorDomain const CPDFDocumentErrorDomain;

NS_ERROR_ENUM(CPDFDocumentErrorDomain) {
    CPDFDocumentUnknownError  = 1,  // Unknown error.
    CPDFDocumentFileError     = 2,  // File not found or could not be opened.
    CPDFDocumentFormatError   = 3,  // File not in PDF format or corrupted.
    CPDFDocumentPasswordError = 4,  // Password required or incorrect password.
    CPDFDocumentSecurityError = 5,  // Unsupported security scheme.
    CPDFDocumentPageError     = 6   // Page not found or content error.
};

/**
 * An enumeration that specifies document permissions status.
 */
typedef NS_ENUM(NSInteger, CPDFDocumentPermissions) {
    /** The status that indicates no document permissions. */
    CPDFDocumentPermissionsNone = 0,
    /** The status that indicates user document permissions. */
    CPDFDocumentPermissionsUser,
    /** The status that indicates owner document permissions. */
    CPDFDocumentPermissionsOwner
};

typedef NS_OPTIONS(NSInteger, CPDFSearchOptions) {
    CPDFSearchCaseInsensitive = 0,
    /** If not set, it will not match case by default. */
    CPDFSearchCaseSensitive = 1,
    /** If not set, it will not match the whole word by default. */
    CPDFSearchMatchWholeWord = 2,
    /** If not set, it will skip past the current match to look for the next match. */
    CPDFSearchConsecutive = 4
};

/**
 * PDF/A conformance levels.
 */
typedef NS_ENUM(NSInteger, CPDFType) {
    CPDFTypePDF = 0,
    /** PDF/A-1a */
    CPDFTypePDFA1a,
    /** PDF/A-1b */
    CPDFTypePDFA1b,
    /** PDF/A-2a */
    CPDFTypePDFA2a,
    /** PDF/A-2u */
    CPDFTypePDFA2u,
    /** PDF/A-2b */
    CPDFTypePDFA2b,
    /** PDF/A-3a */
    CPDFTypePDFA3a,
    /** PDF/A-3u */
    CPDFTypePDFA3u,
    /** PDF/A-3b */
    CPDFTypePDFA3b
};

typedef NS_ENUM(NSInteger, CPDFStandardType) {
    CPDFStandardTypePDF = 0,
    /** PDF/A-1a */
    CPDFStandardTypePDFA1a,
    /** PDF/A-1b */
    CPDFStandardTypePDFA1b,
    /** PDF/A-2a */
    CPDFStandardTypePDFA2a,
    /** PDF/A-2u */
    CPDFStandardTypePDFA2u,
    /** PDF/A-2b */
    CPDFStandardTypePDFA2b,
    /** PDF/A-3a */
    CPDFStandardTypePDFA3a,
    /** PDF/A-3u */
    CPDFStandardTypePDFA3u,
    /** PDF/A-3b */
    CPDFStandardTypePDFA3b
};

typedef NS_ENUM(NSInteger, CPDFConvertLauguage) {
    CPDFConvertLauguageUnspecified = 0, // Czech Republic
    CPDFConvertLauguageCS_CZ, // Czech Republic
    CPDFConvertLauguageDE_DE, // Germany
    CPDFConvertLauguageEN_GB, // United Kingdom
    CPDFConvertLauguageEN_US, // United States
    CPDFConvertLauguageES_ES, // Spain
    CPDFConvertLauguageFI_FI, // Finland
    CPDFConvertLauguageFR_FR, // France
    CPDFConvertLauguageHU_HU, // Hungary
    CPDFConvertLauguageIT_IT, // Italy
    CPDFConvertLauguageJP_JP, // Japan
    CPDFConvertLauguageKO_KR, // South Korea
    CPDFConvertLauguageNL_BE, // Belgium
    CPDFConvertLauguageNL_NL, // Netherlands
    CPDFConvertLauguageNO_NO, // Norway
    CPDFConvertLauguagePL_PL, // Poland
    CPDFConvertLauguagePT_BR, // Brazil
    CPDFConvertLauguagePT_PT, // Portugal
    CPDFConvertLauguageRU_RU, // Russia
    CPDFConvertLauguageSK_SK, // Slovakia
    CPDFConvertLauguageSV_SE, // Sweden
    CPDFConvertLauguageTR_TR, // Turkey
    CPDFConvertLauguageZH_CN, // China
    CPDFConvertLauguageZH_TW, // Taiwan
    CPDFConvertLauguageZH_HK, // Hong Kong
    CPDFConvertLauguageZH_MO  // Macau
};

/**
 * Conformance part of a PDF standard.
 *
 * The ordering is stable and safe to persist.
 */
typedef NS_ENUM(NSInteger, CPDFPartType) {
    CPDFPartTypeNone,
    CPDFPartTypePDF_a,
    CPDFPartTypePDF_b,
    CPDFPartTypePDF_u,
    CPDFPartTypePDF_e,  // PDF/A-4e. Only reported by -standardType; not a conversion or validation target.
    CPDFPartTypePDF_f,  // PDF/A-4f. Only reported by -standardType; not a conversion or validation target.
    CPDFPartTypePDF_p,  // PDF/X-4p when used with typenum 4. Validation target only.
    CPDFPartTypePDF_g,  // PDF/X-5g when used with typenum 5. Validation target only.
    CPDFPartTypePDF_n,  // PDF/X-5n when used with typenum 5. Validation target only.
    CPDFPartTypePDF_pg, // PDF/X-5pg when used with typenum 5. Validation target only.
};

/**
 * Family of a PDF standard.
 *
 * The ordering is stable and safe to persist.
 */
typedef NS_ENUM(NSInteger, CPDFStandardFormat) {
    CPDFStandardFormatPDF,
    CPDFStandardFormatPDFA,
    CPDFStandardFormatPDFX,
    CPDFStandardFormatPDFE,
    CPDFStandardFormatPDFUA,
    CPDFStandardFormatPDFVT,
    /** ZUGFeRD / Factur-X e-invoice: PDF/A-3 with the invoice XML embedded as an associated file. */
    CPDFStandardFormatZUGFeRD
};

/**
 * ZUGFeRD / Factur-X specification generation of the embedded invoice.
 */
typedef NS_ENUM(NSInteger, CPDFZUGFeRDVersion) {
    /** Derive the version from the root element of the invoice XML. */
    CPDFZUGFeRDVersionAuto = 0,
    /** ZUGFeRD 1.0 (rsm:CrossIndustryDocument). */
    CPDFZUGFeRDVersion1,
    /** ZUGFeRD 2.x / Factur-X 1.0 (rsm:CrossIndustryInvoice). */
    CPDFZUGFeRDVersion2
};

/**
 * Severity of a standard validation issue.
 */
typedef NS_ENUM(NSInteger, CPDFStandardValidationSeverity) {
    CPDFStandardValidationSeverityError = 0,
    CPDFStandardValidationSeverityWarning,
    CPDFStandardValidationSeverityInfo
};

/**
 * Conformance verdict of a standard validation.
 */
typedef NS_ENUM(NSInteger, CPDFStandardValidationConformance) {
    /** The rule set ran to completion and no error-level issue was found. */
    CPDFStandardValidationConformanceCompliant = 0,
    /** At least one error-level issue was found. */
    CPDFStandardValidationConformanceNonCompliant,
    /** No conclusion was reached. This is neither a pass nor a failure. */
    CPDFStandardValidationConformanceUnknown
};

/**
 * Why a standard validation stopped before running its whole rule set.
 */
typedef NS_ENUM(NSInteger, CPDFStandardValidationTermination) {
    /** The validation was not terminated early. */
    CPDFStandardValidationTerminationNone = 0,
    /** The target conformance level is not implemented by the core; no rule ran. */
    CPDFStandardValidationTerminationUnsupportedTarget,
    /** Empty document, unreadable page or parse failure. */
    CPDFStandardValidationTerminationDocumentUnavailable,
    /** The validator failed internally; its conclusion cannot be trusted. */
    CPDFStandardValidationTerminationInternalError
};

/**
 * Kind of content a successful standard conversion removed or altered.
 */
typedef NS_ENUM(NSInteger, CPDFStandardConversionWarningType) {
    /** Annotations removed from a page (markup, stamps, links, ...). */
    CPDFStandardConversionWarningTypeAnnotationRemoved = 0,
    /** Interactive form fields or their widgets removed. */
    CPDFStandardConversionWarningTypeFormFieldRemoved,
    /** Page content removed (shadings, images, reference XObjects, ...). */
    CPDFStandardConversionWarningTypePageContentRemoved,
    /** Text made invisible because its font could not be embedded. */
    CPDFStandardConversionWarningTypeTextHidden,
    /** Transparency (soft masks, constant alpha, blend modes) removed. */
    CPDFStandardConversionWarningTypeTransparencyRemoved,
    /** The output was produced, but some conformance rules could not be verified; see `message`. */
    CPDFStandardConversionWarningTypeUnverifiedRules
};

typedef NS_ENUM(NSInteger, CPDFDocumentEncryptionLevel) {
    CPDFDocumentEncryptionLevelRC4 = 0,
    CPDFDocumentEncryptionLevelAES128,
    CPDFDocumentEncryptionLevelAES256,
    //If the encryption level is set to CPDFDocumentEncryptionLevelNoEncryptAlgo, it is equivalent to encrypting with the RC4 algorithm; if the document encryption level obtained is CPDFDocumentNoEncryptAlgo, it means that the document is not encrypted.
    CPDFDocumentEncryptionLevelNoEncryptAlgo
};

typedef NS_ENUM(NSInteger, CPDFSignaturePermissions) {
    CPDFSignaturePermissionsNone = 0,
    CPDFSignaturePermissionsForbidChange,
    CPDFSignaturePermissionsFillSign,
    CPDFSignaturePermissionsAnnotationFillSign,
};


#pragma mark - Standard conversion errors

/**
 * Error domain for PDF standard conversion failures.
 */
extern NSErrorDomain _Nonnull const CPDFStandardConversionErrorDomain;

/**
 * Why a standard conversion failed.
 *
 * `None` is not represented here because it never surfaces as an NSError.
 */
typedef NS_ERROR_ENUM(CPDFStandardConversionErrorDomain, CPDFStandardConversionError) {
    CPDFStandardConversionErrorInvalidInput = 1,
    CPDFStandardConversionErrorIccProfileMissing = 2,
    CPDFStandardConversionErrorUnsupportedFormat = 3,
    CPDFStandardConversionErrorFontOrUnicodeMapping = 4,
    CPDFStandardConversionErrorColorConversionUnsupported = 5,
    CPDFStandardConversionErrorStructureGenerationFailed = 6,
    CPDFStandardConversionErrorConversionFailed = 7,
    /** The conversion failed outside the core call (temporary copy, reload, or final save), so no core
        failure code exists. NSLocalizedFailureReasonErrorKey describes the failing step. */
    CPDFStandardConversionErrorUnknown = 100,
};

#pragma mark - XFDF / FDF export

/**
 * The output format used when exporting annotations or form fields.
 */
typedef NS_ENUM(NSInteger, CPDFXFDFFormat) {
    /** XML Forms Data Format (XFDF). */
    CPDFXFDFFormatXFDF = 0,
    /** Forms Data Format (FDF). The output may contain binary data. */
    CPDFXFDFFormatFDF
};

/**
 * Error domain for annotation / form field XFDF or FDF export failures.
 */
extern NSErrorDomain _Nonnull const CPDFXFDFErrorDomain;

/**
 * Why an annotation / form field XFDF or FDF export failed.
 */
typedef NS_ERROR_ENUM(CPDFXFDFErrorDomain, CPDFXFDFError) {
    /** An unspecified failure was reported by the core. */
    CPDFXFDFErrorUnknown = 1,
    /** A required argument (such as the output path) is nil or empty. */
    CPDFXFDFErrorInvalidArgument = 2,
    /** The license does not allow annotation or form XFDF operations. */
    CPDFXFDFErrorFeatureNotLicensed = 3,
    /** The document is not open or its structure (trailer / root / AcroForm) is missing. */
    CPDFXFDFErrorDocumentNotExist = 4,
    /** The output file could not be created or written. */
    CPDFXFDFErrorPathNotExist = 5,
    /** The annotation list is empty, or every annotation of it is invalid (removed from its page or otherwise unusable). */
    CPDFXFDFErrorAnnotationNotExist = 6,
    /** The widget list is empty, or every widget of it is invalid (removed from its page or otherwise unusable). */
    CPDFXFDFErrorWidgetNotExist = 7,
    /** The annotation or widget belongs to a different document. */
    CPDFXFDFErrorTargetNotInDocument = 8,
    /** The target is of the wrong kind, e.g. a widget passed to an annotation export method or a non-widget passed to a form field export method. */
    CPDFXFDFErrorInvalidTarget = 9,
};

#pragma mark - Compress errors

/**
 * Error domain for -compressToURL:params:result:error: failures.
 */
extern NSErrorDomain _Nonnull const CPDFCompressErrorDomain;

/**
 * Why -compressToURL:params:result:error: failed. NSLocalizedFailureReasonErrorKey carries details.
 */
typedef NS_ERROR_ENUM(CPDFCompressErrorDomain, CPDFCompressError) {
    /** The core compressor failed (or reported an unsuccessful or cancelled result). */
    CPDFCompressErrorFailed = 1,
    /** The destination URL is nil or not a file URL. */
    CPDFCompressErrorInvalidArgument = 2,
    /** The document is not open. */
    CPDFCompressErrorDocumentNotExist = 3,
    /** The destination is the file the document was opened from. */
    CPDFCompressErrorDestinationIsSource = 4,
    /** The destination directory does not exist or is not writable. */
    CPDFCompressErrorDestinationNotWritable = 5,
    /** The parameters are out of range (image options or MRC options). */
    CPDFCompressErrorInvalidParams = 6,
    /** The license does not allow compressing files (CPDFKitLicense allowsCompressFile). */
    CPDFCompressErrorFeatureNotLicensed = 7,
};

#pragma mark - Redaction workflow types

/**
 * Error domain for the redaction search, mark, region mark and verify methods of CPDFDocument.
 */
extern NSErrorDomain _Nonnull const CPDFRedactErrorDomain;

/**
 * Why a redaction search, mark or verification failed. NSLocalizedFailureReasonErrorKey carries the
 * message reported by the core, when there is one.
 */
typedef NS_ERROR_ENUM(CPDFRedactErrorDomain, CPDFRedactError) {
    /** The core rejected the search (for example an invalid regular expression). */
    CPDFRedactErrorSearchFailed = 1,
    /**
     * The search text is nil or cannot be converted to UTF-8, or the document is not open. For
     * -addRedactionRegion:atPageIndex:style:error: also an out-of-range page index, an empty or
     * non-finite rect, or a page that could not be loaded.
     */
    CPDFRedactErrorInvalidArgument = 2,
    /** The license does not allow security redaction. */
    CPDFRedactErrorNotAllowed = 3,
    /**
     * The core did not create the redaction annotation, or it was created but could not be wrapped.
     * In the second case the annotation remains in the document (isNewModified is set), so do not
     * retry: that would add a duplicate. Re-read the page annotations instead.
     */
    CPDFRedactErrorMarkFailed = 4,
};

/**
 * How the text passed to the redaction search is interpreted.
 */
typedef NS_ENUM(NSInteger, CPDFRedactTextMatchMode) {
    /** The text is matched literally. */
    CPDFRedactTextMatchModeLiteral = 0,
    /** The text is an ECMAScript regular expression, evaluated independently for every page. */
    CPDFRedactTextMatchModeRegex,
};

/**
 * Built-in regular expressions for common sensitive data, see +regexPatternForCommonPattern:.
 */
typedef NS_ENUM(NSInteger, CPDFRedactCommonPattern) {
    /** E-mail addresses. */
    CPDFRedactCommonPatternEmail = 0,
    /** IPv4 addresses. */
    CPDFRedactCommonPatternIPv4Address,
    /** http:// and https:// URLs. */
    CPDFRedactCommonPatternHTTPURL,
};

@class CPDFAnnotation, CPDFWidgetAnnotation, CPDFRedactAnnotation;

typedef NSString *CPDFDocumentOptimizeOption NS_STRING_ENUM;

extern CPDFDocumentOptimizeOption const CPDFDocumentImageQualityOption; // NSNumber for the image quality.

typedef NSString *CPDFDocumentAttribute NS_STRING_ENUM;

extern CPDFDocumentAttribute const CPDFDocumentTitleAttribute;             // NSString containing document title.
extern CPDFDocumentAttribute const CPDFDocumentAuthorAttribute;            // NSString containing document author.
extern CPDFDocumentAttribute const CPDFDocumentSubjectAttribute;           // NSString containing document title.
extern CPDFDocumentAttribute const CPDFDocumentCreatorAttribute;           // NSString containing name of app that created document.
extern CPDFDocumentAttribute const CPDFDocumentProducerAttribute;          // NSString containing name of app that produced PDF data.
extern CPDFDocumentAttribute const CPDFDocumentKeywordsAttribute;          // NSString containing document keywords.
extern CPDFDocumentAttribute const CPDFDocumentCreationDateAttribute;      // NSString representing document creation date.
extern CPDFDocumentAttribute const CPDFDocumentModificationDateAttribute;  // NSString representing last document modification date.

typedef NSString *CPDFDocumentWriteOption NS_STRING_ENUM;

extern CPDFDocumentWriteOption const CPDFDocumentOwnerPasswordOption;      // NSString for the owner's password.
extern CPDFDocumentWriteOption const CPDFDocumentUserPasswordOption;       // NSString for the user's password.
extern CPDFDocumentWriteOption const CPDFDocumentEncryptionLevelOption;

#if TARGET_OS_IPHONE
/**
 * NSNumber (BOOL). Encrypt only the embedded files (attachments) instead of the whole document.
 *
 * @discussion Not supported yet. YES is refused until the core library encrypts embedded file streams (known core
 * issue PSO-IF-18: the attachment streams stay unencrypted and the plain user password ends up in /O):
 * -writeToURL:withOptions:isSaveFontSubset: returns NO without writing a file and logs the reason. NO encrypts the whole
 * document, which is also the behaviour when the option is absent. Once passed as NO, it stays in effect for later saves
 * of the same document.
 */
extern CPDFDocumentWriteOption _Nonnull const CPDFDocumentEncryptAttachmentsOnlyOption;
#endif

extern CPDFDocumentWriteOption const CPDFDocumentAllowsPrintingOption;
extern CPDFDocumentWriteOption const CPDFDocumentAllowsHighQualityPrintingOption;
extern CPDFDocumentWriteOption const CPDFDocumentAllowsCopyingOption;
extern CPDFDocumentWriteOption const CPDFDocumentAllowsDocumentChangesOption;
extern CPDFDocumentWriteOption const CPDFDocumentAllowsDocumentAssemblyOption;
extern CPDFDocumentWriteOption const CPDFDocumentAllowsCommentingOption;
extern CPDFDocumentWriteOption const CPDFDocumentAllowsFormFieldEntryOption;

// NSNumber (BOOL). Whether an encrypted save also encrypts the document metadata (XMP). YES (the default
// when absent) encrypts it with the rest of the document. NO keeps it in plain text and writes
// /EncryptMetadata false, so that it stays readable, e.g. by search engines; some readers ignore that
// flag and cannot read the metadata. Once passed it stays in effect for later saves of the same document.
extern CPDFDocumentWriteOption const CPDFDocumentEncryptMetadataOption;

@class CPDFPage, CPDFOutline, CPDFBookmark, CPDFWatermark, CPDFHeaderFooter, CPDFBates, CPDFBackground, CPDFSelection,CPDFSignature,CPDFSignatureWidgetAnnotation;

@protocol CPDFDocumentDelegate;

#pragma mark - CPDFStandardMode

/**
 * A PDF standard target, used both to report the standard a document already
 * conforms to and to request a conversion.
 *
 * The conformance level is expressed as the triple (format, typenum, partType) —
 * e.g. PDF/A-2b is (CPDFStandardFormatPDFA, 2, CPDFPartTypePDF_b).
 *
 * Supported conversion targets (format / typenum / partType):
 *
 *  - PDF/A-1a, 1b                 CPDFStandardFormatPDFA   1       a, b
 *  - PDF/A-2a, 2u, 2b             CPDFStandardFormatPDFA   2       a, u, b
 *  - PDF/A-3a, 3u, 3b             CPDFStandardFormatPDFA   3       a, u, b
 *  - PDF/X-1a, X-3, X-4           CPDFStandardFormatPDFX   1, 3, 4 None
 *  - PDF/E-1                      CPDFStandardFormatPDFE   1       None
 *  - PDF/UA-1                     CPDFStandardFormatPDFUA  1       None
 *  - PDF/VT-1, VT-2               CPDFStandardFormatPDFVT  1, 2    None
 *  - ZUGFeRD / Factur-X           CPDFStandardFormatZUGFeRD ignored ignored
 *
 * Any other combination is rejected with CPDFStandardConversionErrorUnsupportedFormat.
 * PDF/UA-2 is validation-only: the core library can validate it, but conversion only produces PDF/UA-1.
 *
 * A ZUGFeRD conversion always produces PDF/A-3b; typenum and partType are ignored, and the ZUGFeRD
 * version and invoice profile come from CPDFZUGFeRDConfig. -[CPDFDocument standardType] reports such a
 * document as PDF/A-3b (CPDFStandardFormatPDFA, 3, CPDFPartTypePDF_b): the core library does not detect
 * ZUGFeRD; use -validateStandardPDFWithType:basePath: with CPDFStandardFormatZUGFeRD to check for it.
 */
@interface CPDFStandardMode : NSObject

@property (nonatomic,assign) CPDFStandardFormat format;

@property (nonatomic,assign) NSInteger typenum;

@property (nonatomic,assign) CPDFPartType partType;

@end

#pragma mark - CPDFFontSubsetInfo

@interface CPDFFontSubsetInfo : NSObject

/**
 Font name
 */
@property (nonatomic,strong) NSString * _Nullable fontName;

/**
 Whether the font is embedded
 */
@property (nonatomic,assign) BOOL isEmmbeded;

/**
 Font Type
 */
@property (nonatomic,strong) NSString * _Nullable fontType;

/**
 Font encoding
 */
@property (nonatomic,strong) NSString * _Nullable fontEncoding;

/**
 Actual Font used
 */
@property (nonatomic,strong) NSString * _Nullable fontTrueName;

@end

#pragma mark - CPDFUAConfig

@interface CPDFUAConfig : NSObject

@property (nonatomic,assign) CPDFConvertLauguage lauguage;

@property (nonatomic,strong) NSString* title;

@end

#pragma mark - CPDFZUGFeRDConfig

/**
 * Invoice payload for a CPDFStandardFormatZUGFeRD conversion.
 *
 * The SDK cannot synthesise the invoice, so the caller supplies the CII invoice XML, either in memory
 * (invoiceXMLData) or as a file (invoiceXMLPath). The XML is embedded unchanged.
 */
@interface CPDFZUGFeRDConfig : NSObject <NSCopying>

/**
 * Creates a configuration carrying the invoice XML in memory.
 */
- (instancetype _Nonnull)initWithInvoiceXMLData:(NSData * _Nonnull)invoiceXMLData;

/**
 * Creates a configuration that reads the invoice XML from a file.
 */
- (instancetype _Nonnull)initWithInvoiceXMLPath:(NSString * _Nonnull)invoiceXMLPath;

/** The invoice XML. Takes precedence over invoiceXMLPath. */
@property (nonatomic,copy) NSData * _Nullable invoiceXMLData;

/** Path of the invoice XML file. Used only when invoiceXMLData is nil or empty. */
@property (nonatomic,copy) NSString * _Nullable invoiceXMLPath;

/**
 * File name of the embedded invoice. nil or empty uses the name the specification requires:
 * "factur-x.xml" (version 2) or "ZUGFeRD-invoice.xml" (version 1). Readers only look for those
 * names (and "zugferd-invoice.xml"); any other name makes the conversion fail.
 */
@property (nonatomic,copy) NSString * _Nullable attachmentName;

/**
 * Invoice profile written to the XMP ConformanceLevel, e.g. "MINIMUM", "BASIC WL", "BASIC",
 * "EN 16931", "EXTENDED", "XRECHNUNG". nil or empty derives it from the invoice XML.
 */
@property (nonatomic,copy) NSString * _Nullable conformanceLevel;

/** Description (/Desc) of the embedded file. nil or empty uses the core default. */
@property (nonatomic,copy) NSString * _Nullable documentDescription;

/** Specification generation. Default CPDFZUGFeRDVersionAuto. */
@property (nonatomic,assign) CPDFZUGFeRDVersion version;

@end

#pragma mark - CPDFStandardConversionWarning

/**
 * Content a successful standard conversion removed or altered because the target standard does not allow it.
 */
@interface CPDFStandardConversionWarning : NSObject

@property (nonatomic,readonly) CPDFStandardConversionWarningType type;

/** Page the warning belongs to, or -1 when it is not tied to one page. */
@property (nonatomic,readonly) NSInteger pageIndex;

/** How many items this warning stands for; identical warnings are merged. */
@property (nonatomic,readonly) NSInteger count;

/** Human-readable description from the core library. May be empty. */
@property (nonatomic,readonly) NSString * _Nonnull message;

@end

#pragma mark - CPDFStandardValidationIssue

/**
 * A single rule violation (or note) reported by a standard validation.
 */
@interface CPDFStandardValidationIssue : NSObject

/** Numeric issue code reported by the core library. */
@property (nonatomic,readonly) NSInteger code;

/** Identifier of the violated rule, e.g. a clause of the standard. May be empty. */
@property (nonatomic,readonly) NSString * _Nonnull ruleId;

/** Human-readable description of the issue. */
@property (nonatomic,readonly) NSString * _Nonnull message;

/** Page the issue belongs to, or -1 when the issue applies to the whole document. */
@property (nonatomic,readonly) NSInteger pageIndex;

/** Name of the standard the rule belongs to. May be empty. */
@property (nonatomic,readonly) NSString * _Nonnull standardName;

@property (nonatomic,readonly) CPDFStandardValidationSeverity severity;

@end

#pragma mark - CPDFStandardValidationResult

/**
 * A rule the validator could not reach a conclusion on. Diagnostic evidence behind
 * CPDFStandardValidationConformanceUnknown, not a violation.
 */
@interface CPDFStandardValidationDiagnostic : NSObject

- (instancetype _Nonnull)init NS_UNAVAILABLE;

/** Identifier of the rule that was not decided. */
@property (nonatomic,readonly) NSString * _Nonnull ruleId;

/** Machine-readable reason code. Internal vocabulary; do not show it to end users verbatim. */
@property (nonatomic,readonly) NSString * _Nonnull reason;

@end

#pragma mark - CPDFStandardValidationOptions

/**
 * Options for -[CPDFDocument validateStandardPDFWithType:basePath:options:].
 */
@interface CPDFStandardValidationOptions : NSObject <NSCopying>

/**
 * Whether to run heuristic best-practice rules. They only produce warning issues, so this changes
 * the number of issues but never the verdict. Default NO.
 */
@property (nonatomic,assign) BOOL includeAdvisory;

/**
 * Leniency switch, only meaningful for PDF/A level b (1b, 2b, 3b): when YES those targets are
 * validated with the core's strict PDF/A-b variants. It has no effect on any other target. Default NO.
 */
@property (nonatomic,assign) BOOL strict;

/**
 * Set this when the document has not been written to a file yet. Rules defined over raw file bytes
 * (PDF/E) then report as unresolved instead of being judged on the file the document was loaded
 * from. Only the validators that use the unified report model honor it (PDF/E; PDF/VT, which uses
 * a legacy validator, does not).
 *
 * When an options object is passed, the validation method also sets it automatically while
 * -isModified is YES. Note the resulting difference for a modified document: with options:nil
 * PDF/E is judged on the bytes of the file on disk, whereas with a non-nil options object the byte
 * rules come back unresolved, so `passed` is NO and `conformance` is
 * CPDFStandardValidationConformanceUnknown. Save the document first to get a definite verdict.
 * Default NO.
 */
@property (nonatomic,assign) BOOL documentNotSerialised;

@end

/**
 * Result of validating a document against a PDF standard.
 */
@interface CPDFStandardValidationResult : NSObject

/**
 * Whether the document conforms to the requested standard. YES only when `conformance` is
 * CPDFStandardValidationConformanceCompliant. NO does not mean the document violates the standard:
 * check `conformance` and `complete` to tell a failure from an inconclusive run.
 */
@property (nonatomic,readonly) BOOL passed;

/**
 * The verdict. Results from the legacy validators (PDF/A, and PDF/X-1a/3/4 and PDF/VT, ZUGFeRD)
 * only ever report Compliant or NonCompliant.
 */
@property (nonatomic,readonly) CPDFStandardValidationConformance conformance;

/**
 * Whether the rule set ran to completion. An incomplete run is not "non-conforming": it is
 * reported as CPDFStandardValidationConformanceUnknown unless an error was already found.
 */
@property (nonatomic,readonly) BOOL complete;

/** Why the validation stopped early, or CPDFStandardValidationTerminationNone. */
@property (nonatomic,readonly) CPDFStandardValidationTermination termination;

/** Rules that could not be decided. Empty for legacy validators. For diagnostics only. */
@property (nonatomic,readonly) NSArray<CPDFStandardValidationDiagnostic *> * _Nonnull diagnostics;

/**
 * The standard level the document declares, or nil when the document declares no level
 * or the validation does not report one (PDF/E, PDF/UA, PDF/VT, ZUGFeRD, and the PDF/X-4p, X-5g,
 * X-5n and X-5pg targets).
 */
@property (nonatomic,readonly) CPDFStandardMode * _Nullable detectedType;

@property (nonatomic,readonly) NSArray<CPDFStandardValidationIssue *> * _Nonnull issues;

@end

#pragma mark - Redaction workflow

/**
 * Options for -[CPDFDocument findTextForRedaction:options:error:] and
 * -[CPDFDocument verifyNoTextForRedaction:options:remainingMatches:error:].
 */
@interface CPDFRedactSearchOptions : NSObject <NSCopying>

/** Literal or regular-expression matching. Default CPDFRedactTextMatchModeLiteral. */
@property (nonatomic,assign) CPDFRedactTextMatchMode mode;

/** Whether matching is case sensitive. Default YES. */
@property (nonatomic,assign) BOOL caseSensitive;

/** Whether only whole words match. Default NO. */
@property (nonatomic,assign) BOOL wholeWord;

/** Index of the first page searched. Default 0. */
@property (nonatomic,assign) NSInteger firstPageIndex;

/** Index of the last page searched (inclusive); -1 means the last page of the document. Default -1. */
@property (nonatomic,assign) NSInteger lastPageIndex;

/** Caller-defined identifier copied into every match found with these options. Default nil. */
@property (nonatomic,copy) NSString * _Nullable ruleID;

@end

/**
 * A text match found by -[CPDFDocument findTextForRedaction:options:error:]. Matches are read-only
 * search results: review them, then pass the ones to remove to
 * -[CPDFDocument markRedactionsForMatches:style:coveredRegionRatio:]. A match refers to a page of
 * the document that produced it.
 */
@interface CPDFRedactTextMatch : NSObject

- (instancetype _Nonnull)init NS_UNAVAILABLE;

/** Index of the page the match is on. */
@property (nonatomic,readonly) NSUInteger pageIndex;

/** Character range of the match in the page text, in the same index space as CPDFSelection.range. */
@property (nonatomic,readonly) NSRange range;

/** The matched text. */
@property (nonatomic,readonly) NSString * _Nonnull text;

/**
 * Quadrilaterals covering the match, four points per quadrilateral, as NSValue-wrapped
 * CGPoint (NSPoint on macOS) in page space (points, origin at the bottom left of the unrotated
 * page) — the same space as CPDFSelection and CPDFAnnotation bounds.
 */
@property (nonatomic,readonly) NSArray<NSValue *> * _Nonnull quadPoints;

/** The ruleID of the search options that produced the match, or nil. */
@property (nonatomic,readonly) NSString * _Nullable ruleID;

@end

/**
 * Appearance of the pending Redact annotations created by
 * -[CPDFDocument markRedactionsForMatches:style:coveredRegionRatio:]. These are the values
 * CPDFRedactAnnotation exposes as interiorColor, borderColor and overlayText.
 */
@interface CPDFRedactMarkStyle : NSObject <NSCopying>

/**
 * Fill color drawn over the removed content once the redaction is applied. Default black.
 * nil (or a fully transparent color) leaves no fill, like -[CPDFRedactAnnotation setInteriorColor:nil].
 * The alpha component is otherwise ignored.
 */
@property (nonatomic,strong) CPDFKitPlatformColor * _Nullable fillColor;

/**
 * Border color of the annotation in its marked (not yet applied) state. Default red.
 * nil (or a fully transparent color) leaves no border color, like -[CPDFRedactAnnotation setBorderColor:nil].
 * The alpha component is otherwise ignored.
 */
@property (nonatomic,strong) CPDFKitPlatformColor * _Nullable outlineColor;

/** Text drawn over the removed content once the redaction is applied. Default nil (none). */
@property (nonatomic,copy) NSString * _Nullable overlayText;

@end

/**
 * Outcome of -[CPDFDocument applyMarkedRedactions].
 */
@interface CPDFRedactApplyResult : NSObject

/** Number of pages in the document that the core processed. */
@property (nonatomic,readonly) NSInteger pagesTotal;

/** Number of pages on which pending redactions were applied. */
@property (nonatomic,readonly) NSInteger pagesApplied;

/** Indexes of the pages that could not be processed. Empty on success. */
@property (nonatomic,readonly) NSIndexSet * _Nonnull failedPageIndexes;

/**
 * YES when the core processed the document and no page failed. NO when any page failed, and also
 * when nothing was attempted (the license lacks Security Redaction or the document is not
 * available); in that case pagesTotal is 0 and failedPageIndexes is empty.
 */
@property (nonatomic,readonly) BOOL success;

@end

/**
 * Which navigation list a CPDFOutlineSearchResult came from.
 */
typedef NS_ENUM(NSInteger, CPDFOutlineSearchResultKind) {
    /** A node of the outline tree (see -[CPDFDocument outlineRoot]). */
    CPDFOutlineSearchResultKindOutline = 0,
    /** A reading bookmark (see -[CPDFDocument bookmarks]). */
    CPDFOutlineSearchResultKindBookmark = 1
};

/**
 * One hit found by -[CPDFDocument searchOutlineWithString:options:]. A title containing the query several
 * times produces one result per hit. Results are read-only snapshots, valid while the outline tree and the
 * bookmark list are not modified.
 */
@interface CPDFOutlineSearchResult : NSObject

- (instancetype _Nonnull)init NS_UNAVAILABLE;

/** Whether the hit is in an outline node or in a reading bookmark. */
@property (nonatomic,readonly) CPDFOutlineSearchResultKind kind;

/**
 * For CPDFOutlineSearchResultKindOutline, the outline node containing the hit, reached from
 * -[CPDFDocument outlineRoot] through indexPath. nil for bookmarks or when the path no longer resolves.
 */
@property (nonatomic,readonly) CPDFOutline * _Nullable outline;

/**
 * For CPDFOutlineSearchResultKindOutline, child indexes from the outline root: {0, 2, 1} is
 * [[[root childAtIndex:0] childAtIndex:2] childAtIndex:1]. nil for bookmarks.
 */
@property (nonatomic,readonly) NSIndexPath * _Nullable indexPath;

/** For CPDFOutlineSearchResultKindBookmark, the bookmark containing the hit, from -[CPDFDocument bookmarks]; nil otherwise. */
@property (nonatomic,readonly) CPDFBookmark * _Nullable bookmark;

/** For CPDFOutlineSearchResultKindBookmark, the index of bookmark in -[CPDFDocument bookmarks]; -1 otherwise. */
@property (nonatomic,readonly) NSInteger bookmarkIndex;

/** The full title of the node or bookmark. */
@property (nonatomic,readonly) NSString * _Nonnull title;

/** Range of the hit within title, in UTF-16 code units (NSString indexes). */
@property (nonatomic,readonly) NSRange range;

/** The matched text, i.e. the substring of title at range. */
@property (nonatomic,readonly) NSString * _Nonnull matchedText;

/** Number of levels below the outline root; top-level nodes and bookmarks are 0. */
@property (nonatomic,readonly) NSInteger depth;

/** Index of the destination page, or -1 when the node has no destination or an external / unresolvable one. */
@property (nonatomic,readonly) NSInteger pageIndex;

@end

/**
 * An object that represents a PDF file and defines methods for writing, searching, and selecting PDF data.
 *
 * @discussion The other utility classes are either instantiated from methods in CPDFDocument, as are CPDFPage and CPDFOutline; or support it, as do CPDFWatermark and CPDFDestination.
 * You initialize a CPDFDocument object with a URL to a PDF file. You can then ask for the page count, add or delete pages, perform a find, or parse selected content into an NSString object.
 */


@class CPDFPageDrawRectOptions, CPDFAnnotationSearchResult;

@interface CPDFDocument : NSObject

#pragma mark - Initializers

/**
 * Initializes a CPDFDocument object with new PDF.
 */
- (instancetype)init;

/**
 * Initializes a CPDFDocument object with the contents at the specified URL.
 */
- (instancetype)initWithURL:(NSURL *)url;

#pragma mark - Accessors

/**
 * The object acting as the delegate for the CPDFDocument object.
 *
 * @see CPDFDocumentDelegate
 */
@property (nonatomic,weak) id<CPDFDocumentDelegate> delegate;

/**
 * The URL for the document.
 *
 * @discussion May return NULL if the document was created from an new object.
 */
@property (nonatomic,readonly) NSURL *documentURL;

/**
 * The password for the document.
 *
 * @discussion May return NULL if the document is not an encrypted document.
 */
@property (nonatomic,readonly) NSString *password;

/**
 * Error message for the document loading.
 *
 * @discussion To determine the error type, use the code to obtain error of type CPDFDocumentErrorDomain.
 * Except for the CPDFDocumentPasswordError error, other errors cannot open the document.
 * If CPDFDocumentPasswordError, reading the document requires a password.
 */
@property (nonatomic,readonly) NSError *error;

/**
 * A Boolean value specifying whether the document is encrypted.
 *
 * @discussion Whether the PDF is encrypted. With the right password, a PDF can be unlocked - nonetheless, the PDF still indicates that it is encrypted - just no longer locked.
 * Some PDF's may be encrypted but can be unlocked with the empty string. These are unlocked automatically.
 */
@property (nonatomic,readonly) BOOL isEncrypted;

/**
 * A Boolean value indicating whether the document is locked.
 *
 * @discussion Only encrypted documents can be locked. Use the unlockWithPassword: method to unlock a document using a password.
 */
@property (nonatomic,readonly) BOOL isLocked;

/**
 * A Boolean value indicating whether the core library had to repair the document while loading it.
 *
 * @discussion YES when the file was damaged (for example a broken cross-reference table or a
 * truncated file) and was reconstructed during loading; the document can still be used normally.
 * NO when the file loaded as is, or when no document is loaded.
 */
@property (nonatomic,readonly) BOOL hasRepaired;

/**
 * A Boolean value indicating whether the document is image.
 */
- (BOOL)isImageDocument;

/**
 * Attempts to unlock an encrypted document.
 *
 * @discussion If the password is correct, this method returns YES, and a CPDFDocumentDidUnlockNotification notification is sent.
 * Once unlocked, you cannot use this function to relock the document.
 * @param password The password to unlock an encrypted document (you cannot lock an unlocked PDF document by using an incorrect password).
 */
- (BOOL)unlockWithPassword:(NSString *)password;

/**
 * Whether the owner password is correct.
 * @param password Owner password.
 * @return Whether the password is correct.
 *
 **/
- (BOOL)checkOwnerPassword:(NSString *)password;

/**
 * Whether the secured PDF document is unlocked.
 * @return Return the result of whether the secured PDF document is unlocked.
 */
- (BOOL)isCheckOwnerUnlocked;

/**
 * The major version of the document.
 *
 * @discussion PDF version of the PDF file (example: major version = 1; PDF v1.4).
 */
@property (nonatomic,readonly) NSInteger majorVersion;
/**
 * The minor version of the document.
 *
 * @discussion PDF version of the PDF file (example: minor version = 4; PDF v1.4).
 */
@property (nonatomic,readonly) NSInteger minorVersion;

/**
 * The permissions status of the PDF document.
 *
 * @discussion Returns the permissions status of the PDF document. You have CPDFDocumentPermissionsNone status for an encrypted
 * document that you have not supplied either a valid user or owner password. For a document with no encryption, you automatically have CPDFDocumentPermissionsUser status.
 * @see CPDFDocumentPermissions
 */
@property (nonatomic,readonly) CPDFDocumentPermissions permissionsStatus;

/**
 * A Boolean value indicating whether the document allows printing.
 */
@property (nonatomic,readonly) BOOL allowsPrinting;
/**
 * A Boolean value indicating whether the document allows printing in high fidelity.
 */
@property (nonatomic,readonly) BOOL allowsHighQualityPrinting;
/**
 * A Boolean value indicating whether the document allows copying of content to the Pasteboard.
 */
@property (nonatomic,readonly) BOOL allowsCopying;
/**
 * A Boolean value indicating whether you can modify the document contents except for document attributes.
 */
@property (nonatomic,readonly) BOOL allowsDocumentChanges;
/**
 * A Boolean value indicating whether you can manage a document by inserting, deleting, and rotating pages.
 */
@property (nonatomic,readonly) BOOL allowsDocumentAssembly;
/**
 * A Boolean value indicating whether you can create or modify document annotations, including form field entries.
 */
@property (nonatomic,readonly) BOOL allowsCommenting;
/**
 * A Boolean value indicating whether you can modify form field entries even if you can't edit document annotations.
 */
@property (nonatomic,readonly) BOOL allowsFormFieldEntry;


@property (nonatomic,readonly) CPDFDocumentEncryptionLevel encryptionLevel;

- (NSArray <CPDFFontSubsetInfo *>* _Nullable)getSubsetFontInfos;

#pragma mark - Save

/**
 * A Boolean value indicating whether the document has been modified.
 */
- (BOOL)isModified;

/**
 * Writes the document to a location specified by the passed-in URL.
 *
 * @discussion If the document contains a completed digital signature, it is saved incrementally:
 * the bytes it was opened from are kept unchanged and only the modifications are appended, so
 * existing signatures (including certification signatures) stay valid. An unmodified signed
 * document is written byte for byte. In that case `isSaveFontSubset` is ignored, because
 * subsetting fonts would require rewriting the whole file.
 */
- (BOOL)writeToURL:(NSURL *)url isSaveFontSubset:(BOOL)isSaveFontSubset;

/**
 * Writes the document to the specified URL with the specified options.
 *
 * @discussion Set the password to the document by setting options.
 * By default the document metadata (XMP) is encrypted with the rest of the document; pass
 * CPDFDocumentEncryptMetadataOption = NO to keep it in plain text and write /EncryptMetadata false.
 * On iOS, CPDFDocumentEncryptAttachmentsOnlyOption = YES is not supported yet: the method returns NO
 * without writing a file (PSO-IF-18).
 * @param options CPDFDocumentOwnerPasswordOption, CPDFDocumentUserPasswordOption, CPDFDocumentEncryptionLevelOption,
 * the CPDFDocumentAllows...Option permissions, CPDFDocumentEncryptMetadataOption and, on iOS,
 * CPDFDocumentEncryptAttachmentsOnlyOption.
 */
- (BOOL)writeToURL:(NSURL *)url withOptions:(NSDictionary<CPDFDocumentWriteOption, id> *)options isSaveFontSubset:(BOOL)isSaveFontSubset;

/**
 * Writes the document to the specified URL after flattening.
 */
- (BOOL)writeFlattenToURL:(NSURL *)url isSaveFontSubset:(BOOL)isSaveFontSubset;

/**
 * Writes the document to the specified URL after removing annotions and form field entries.
 */
- (BOOL)writeContentToURL:(NSURL *)url isSaveFontSubset:(BOOL)isSaveFontSubset;

/**
 * Writes the document to the specified URL after removing permissions.
 */
- (BOOL)writeDecryptToURL:(NSURL *)url isSaveFontSubset:(BOOL)isSaveFontSubset;

#pragma mark - Compress

/// Compress File
///@discussion
/// Runs synchronously; completionHandler is called before the method returns. Requires the
/// compress-file license permission; without it nothing is written and completionHandler is
/// called with NO.
///
/// The output is written to a temporary file first; an existing file at url is replaced only
/// after the optimized copy was saved successfully, so a failed or cancelled run leaves it
/// untouched. cancelHandler is also polled while the core optimizes. Note: this method optimizes
/// the open document in place before writing the copy; cancelling cannot undo changes already
/// applied to the open document. Use -compressToURL:params:progressHandler:cancellationToken:result:error:
/// to leave the open document unchanged.
/// @param
///     url
///         file to save url
///
/// @param
///     options
///         key1 : CPDFOptimizeCOLImageOptionKey
///         value1 : CPDFOptimizeImageOption (NSValue )
///         [NSValue valueWithBytes:&imageOption objCType:@encode(CPDFOptimizeImageOption)];
///         see CPDFOptimizeOption.h
///
///         key2 : CPDFOptimizeFlagKey
///         value2 : CPDF_OPTIMIZE_FLAG (NSNumber )
///         [NSNumber numberWithInt:CPDF_OPTIMIZE_FLAG]
///         see CPDFOptimizeOption.h
///
/// @param
///     progressHandler
///         progressHandler
///
/// @param
///     cancelHandler
///         cancelHandler
///
/// @param
///     completionHandler
///         completionHandler
///
/// ```
/// sample code :
///
///CPDF_OPTIMIZE_FLAG optimize_flag;
///CPDFOptimizeImageOption imageOption;
///
///optimize_flag = 0xFF | CPDFOPTIMIZE_FLAG_RMHIDERLAYER | CPDFOPTIMIZE_FLAG_RMUNUSEDTARGET | CPDFOPTIMIZE_FLAG_USEFLATE | CPDFOPTIMIZE_FLAG_FLAT_REPLACELZW | CPDFOPTIMIZE_FLAG_RMJSACTION | CPDFOPTIMIZE_FLAG_RMREPLACEIMAGE | CPDFOPTIMIZE_FLAG_OPTIMIZEPAGECONTENT;
///
///imageOption.uperPpi = 225;
///imageOption.targetPpi = 150;
///imageOption.compAlg = CPDFCOMP_ALG_JPEG2000;
///imageOption.quality = 40;
///imageOption.blockSize = 256;
///
///[self.pdfDocument writeOptimizeToURL:[NSURL fileURLWithPath:targetPath]
///                         withOptions:@{CPDFOptimizeCOLImageOptionKey:[NSValue valueWithBytes:&imageOption objCType:@encode(CPDFOptimizeImageOption)],
///                                       CPDFOptimizeFlagKey:[NSNumber numberWithInt:optimize_flag]}
///                     progressHandler:^(float cPageIndex, float totalPageIndex) {
///    if (self.cPageIndex != cPageIndex) {
///        self.cPageIndex = cPageIndex;
///        if (progressHandle) {
///            progressHandle(cPageIndex/totalPageIndex);
///        }
///    }
///}
///                       cancelHandler:^BOOL{
///    return self.hasCanceled;
///}
///                   completionHandler:^(BOOL finished) {
///    if (progressHandle) {
///        progressHandle(1.0);
///        sleep(0.01);
///    }
///    if (completeHandle) {
///        completeHandle(finished);
///    }
///}];
///```
- (void)writeOptimizeToURL:(NSURL *)url
       withOptimizeOptions:(NSDictionary *)options
           progressHandler:(void (^_Nullable)(float cPageIndex, float totalPageIndex))progressHandler
             cancelHandler:(BOOL (^_Nullable)(void))cancelHandler
         completionHandler:(void (^_Nullable)(BOOL finished))completionHandler;

/**
 * Compresses the document and writes the result to a new file: recompresses images (with Mixed
 * Raster Content layer separation for full-page scans when profitable), compresses uncompressed
 * streams and packs object streams. Document content (annotations, forms, links, metadata,
 * attachments) is kept; unreferenced objects are dropped.
 *
 * @discussion This method is synchronous and runs the whole operation before returning. For progress
 * or cancellation use -compressToURL:params:progressHandler:cancellationToken:result:error: instead.
 * Call it from a background queue for large documents.
 *
 * Requires the compress-file license permission; without it the method writes nothing and fails
 * with CPDFCompressErrorFeatureNotLicensed.
 *
 * MRC is enabled by default (CPDFCompressParams.mrcOptions.enabled) and only applies to documents
 * whose pages are all scanned images; native and mixed documents get ordinary compression. See
 * CPDFMrcOptions.
 *
 * The document itself is not changed: the method compresses a copy that includes unsaved changes.
 * The destination is replaced only when compression succeeds; on failure an existing file there is
 * left as it was. The working copy and the output both live in the temporary directory until the
 * output is moved, so allow for about twice the document size of free temporary space.
 *
 * @param url    Destination file URL. Must not be the file the document was opened from. An
 *               existing file at the URL is overwritten.
 * @param params Compression parameters. nil uses +[CPDFCompressParams defaultParams].
 * @param result On return, the outcome details; also set on failure once the parameters were accepted
 *               (all zero when the working copy could not be saved or reopened). Pass NULL if not needed.
 * @param error  On failure, a CPDFCompressErrorDomain error. Pass NULL if not needed.
 * @return YES only if the core compressor succeeded, was not cancelled, and the output was moved to url.
 */
- (BOOL)compressToURL:(nonnull NSURL *)url
               params:(nullable CPDFCompressParams *)params
               result:(CPDFCompressResult * _Nullable * _Nullable)result
                error:(NSError * _Nullable * _Nullable)error;

/**
 * Synchronous compression with optional progress and cooperative cancellation. Arguments and file
 * handling are otherwise the same as -compressToURL:params:result:error:.
 *
 * @param progressHandler Optional block, copied and dispatched asynchronously to the main queue.
 * It receives the zero-based index of the page the core is about to process, not a count of completed
 * pages. There is no terminal progress event; use the return value as the outcome. Call compression
 * from a background queue for live updates. Queued progress can arrive after the method returns;
 * deliveries that observe a cancelled token are skipped. Keep the handler nonblocking and avoid
 * calling SDK operations that need the engine lock while compression is running.
 * @param cancellationToken Optional, single-operation token. Call cancel before the operation or from
 * another thread, including from the progress handler. A pre-cancelled token stops before validation;
 * otherwise cancellation is checked at safe points, including before output publication, but cannot
 * interrupt publication after it starts. If cancellation is observed, the method returns NO, leaves
 * the destination unchanged, sets result.cancelled (if supplied), and reports CPDFCompressErrorFailed
 * (if error is supplied).
 */
- (BOOL)compressToURL:(nonnull NSURL *)url
               params:(nullable CPDFCompressParams *)params
      progressHandler:(void (^_Nullable)(NSUInteger pageIndex))progressHandler
    cancellationToken:(nullable CPDFCompressCancellationToken *)cancellationToken
               result:(CPDFCompressResult * _Nullable * _Nullable)result
                error:(NSError * _Nullable * _Nullable)error NS_SWIFT_NOTHROW
    NS_SWIFT_NAME(compress(to:params:progressHandler:cancellationToken:result:error:));

#pragma mark - Memory Distribution

/**
 * Returns a memory distribution analysis for the current document.
 *
 * @discussion This method analyzes the space occupied by different element categories
 * (images, fonts, annotations, etc.) in this PDF document. Use the returned
 * CPDFDocumentMemoryDistribution object to query individual category sizes or the total size.
 * This is useful for understanding document composition before performing optimization.
 *
 * @return A CPDFDocumentMemoryDistribution instance, or nil if the analysis fails.
 *
 * @code
 * CPDFDocumentMemoryDistribution *distribution = [document memoryDistribution];
 * if (distribution) {
 *     uint32_t total = [distribution totalSize];
 *     uint32_t imageSize = [distribution sizeForCategory:CPDFMemoryDistributionCategoryImage];
 * }
 * @endcode
 */
- (nullable CPDFDocumentMemoryDistribution *)memoryDistribution;

#pragma mark - Attributes

/**
 * A dictionary of document metadata.
 *
 * @discussion Metadata is optional for PDF documents. The dictionary may be empty, or only some of the keys may have associated values.
 */
- (NSDictionary<CPDFDocumentAttribute, id> *)documentAttributes;
- (void)setDocumentAttributes:(NSDictionary<CPDFDocumentAttribute, id> *)documentAttributes;

/**
 * The natural language of the document, stored as the /Lang entry of the document catalog
 * (a language tag such as "en-US" or "zh-CN").
 *
 * @discussion nil when the document declares no language or no document is loaded. Setting nil
 * is ignored. The value is written as given and is not validated as a language tag.
 * This is the document-level language; it is independent of CPDFUAConfig.lauguage, which is only
 * used by a PDF/UA conversion.
 */
@property (nonatomic,copy,nullable) NSString *language;

#pragma mark - Outline

/**
 * The document’s root outline to a PDF outline object.
 *
 * @discussion When a PDF document is saved, the outline tree structure is written out to the destination PDF file.
 */
- (CPDFOutline *)outlineRoot;

/**
 * Create a root outline for the document.
 */
- (CPDFOutline *)setNewOutlineRoot;

/**
 * Searches the titles of all outline nodes and reading bookmarks in a single pass.
 *
 * @discussion Bookmark hits come first, then outline hits in depth-first order. Supported options are
 * CPDFSearchCaseSensitive and CPDFSearchMatchWholeWord; CPDFSearchConsecutive has no effect here. Returns an
 * empty array for an empty string or when nothing matches.
 * @see CPDFSearchOptions
 */
- (NSArray<CPDFOutlineSearchResult *> *)searchOutlineWithString:(NSString *)string options:(CPDFSearchOptions)options;

/**
 * Searches the annotation text of every page; see -[CPDFPage searchAnnotationsWithString:options:].
 *
 * @discussion Results are ordered by page index. This loads every page of the document.
 */
- (NSArray<CPDFAnnotationSearchResult *> *)searchAnnotationsWithString:(NSString *)string options:(CPDFSearchOptions)options;

#pragma mark - Bookmark

/**
 * A array of document’s bookmarks.
 */
- (NSArray<CPDFBookmark *> *)bookmarks;

- (void)bookmarksBlock:(void(^)(NSArray<CPDFBookmark *> *))block;
/**
 * Add a bookmark at the specified index number.
 *
 * @discussion Indexes are zero based. This method raises an exception if index is out of bounds.
 */
- (BOOL)addBookmark:(NSString *)label forPageIndex:(NSUInteger)pageIndex;
/**
 * Remove the bookmark at the specified index number.
 *
 * @discussion Indexes are zero based. This method raises an exception if index is out of bounds.
 */
- (BOOL)removeBookmarkForPageIndex:(NSUInteger)pageIndex;
/**
 * Returns the bookmark at the specified index number.
 *
 * @discussion Indexes are zero based. This method raises an exception if index is out of bounds.
 */
- (CPDFBookmark *)bookmarkForPageIndex:(NSUInteger)pageIndex;

- (void)bookmarkForPageIndex:(NSUInteger)pageIndex block:(void (^)(CPDFBookmark *bookmark))block;
#pragma mark - Watermark

/**
 * A array of document’s watermarks.
 */
- (NSArray<CPDFWatermark *> *)watermarks;
/**
 * Add a watermark.
 *
 * @param watermark A PDF watermark object.
 */
- (BOOL)addWatermark:(CPDFWatermark *)watermark;
/**
 * Remove the watermark.
 *
 * @param watermark The PDF watermark object from document’s watermarks.
 */
- (BOOL)removeWatermark:(CPDFWatermark *)watermark;
/**
 * Update the watermark.
 *
 * @param watermark The PDF watermark object from document’s watermarks.
 */
- (BOOL)updateWatermark:(CPDFWatermark *)watermark;

#pragma mark - HeaderFooter

/**
 * Gets the header & footer of the document.
 */
- (CPDFHeaderFooter *)headerFooter;
/**
 * Removes all header & footer settings from the document.
 *
 * @discussion Unlike -[CPDFHeaderFooter clear], which only operates on the header & footer setting loaded by that object, this method removes every header & footer setting.
 * Do not use CPDFHeaderFooter objects obtained before this call; call -headerFooter again to get a new one.
 * @return NO if the feature is not licensed or the document is not opened.
 */
- (BOOL)removeAllHeaderFooters;

#pragma mark - Bates

/**
 * Gets the bates numbers of the document.
 */
- (CPDFBates *)bates;
/**
 * Removes all bates numbers from the document.
 *
 * @discussion Unlike -[CPDFBates clear], which only operates on the bates setting loaded by that object, this method removes every bates setting.
 * Do not use CPDFBates objects obtained before this call; call -bates again to get a new one.
 * @return NO if the feature is not licensed or the document is not opened.
 */
- (BOOL)removeAllBates;

#pragma mark - Background

/**
 * Gets the background of the document.
 */
- (CPDFBackground *)background;
/**
 * Removes all backgrounds from the document.
 *
 * @discussion Unlike -[CPDFBackground clear], which only operates on the background setting loaded by that object, this method removes every background setting.
 * Do not use CPDFBackground objects obtained before this call; call -background again to get a new one.
 * @return NO if the feature is not licensed or the document is not opened.
 */
- (BOOL)removeAllBackgrounds;

#pragma mark - Signature

/**
 * Get the current signature list.
 */
- (NSArray<CPDFSignature *> *)signatures;

/**
 * Delete the corresponding signature
 */
- (void)removeSignature:(CPDFSignature *)signature;

/**
 * Two-phase ("deferred") signing, phase 1, against a signature field this document already
 * has — a template or form-designer PDF where the field is already placed and signing must
 * fill *that* field. No private key is involved: the returned hash goes to an HSM, UKey,
 * cloud KMS or signing service, and phase 2 writes what comes back.
 *
 * `+[CPDFDeferredSignSession prepareWithDocument:sourceData:options:]` covers the other
 * case: it creates the field itself, and refuses a name that is already taken. Both paths
 * converge after phase 1 — the result carries the same `session` string, and both
 * `+[CPDFDeferredSignSession fillSession:…]` methods work on it unchanged. See
 * CPDFDeferredSignSession.h for the rest of the flow.
 *
 * The two settings that apply are parameters rather than a `CPDFDeferredSignPrepareOptions`
 * object, because the field already exists: its name, page and rectangle are fixed, and the
 * CMS attributes of `SignedAttributes` mode are built only when the field is created. An
 * options object here would be eight properties that quietly do nothing.
 *
 * @warning The receiver must be the document loaded from exactly these `sourceData` bytes,
 * and `signatureWidget` must belong to it.
 *
 * @warning The call modifies the receiver in memory. Do not save it afterwards.
 *
 * Requires the digital-signature license. Phase 2 does not re-check it.
 *
 * @param signatureWidget An unsigned signature field of this document. One that already
 * carries a signature is rejected with `sdk.field_already_signed`.
 * @param sourceData The bytes this document was loaded from.
 * @param digestAlgorithm Digest applied to the `/ByteRange` bytes.
 * `CPDFSignatureDigestAlgorithmSHA256`, `CPDFSignatureDigestAlgorithmSHA384` and
 * `CPDFSignatureDigestAlgorithmSHA512` are supported; other values are rejected with
 * `sdk.invalid_argument`. The external signer must use this same one; it is reported back in
 * the result's `digestAlgorithm`.
 * @param estimatedContentsSize `/Contents` placeholder capacity in container bytes; 0
 * selects the default of 16384. Frozen once this returns — a container that does not fit
 * cannot be filled in, and the only remedy is to prepare again with a larger value.
 *
 * @return Never nil; failure is reported through `errorCode` / `errorMessage`. On success,
 * `preparedData` and `session` must both be kept — phase 2 needs them.
 */
- (CPDFDeferredSignPrepareResult *)prepareDeferredSignForSignatureWidget:(CPDFSignatureWidgetAnnotation *)signatureWidget
                                                              sourceData:(NSData *)sourceData
                                                         digestAlgorithm:(CPDFSignatureDigestAlgorithm)digestAlgorithm
                                                   estimatedContentsSize:(NSInteger)estimatedContentsSize;


/**
     * Add a signature to a document.
     * @param url Save path for the signature file.
     * @param widget Signature widget.
     * @param path Certificate file path.
     * @param password Certificate file password
     * @param location The hostname or physical location of the CPU which was used to sign the document.
     * @param reason Signature reason.
     * @param Whether to set dynamic appearance
     * @param type Modify permission type. See more types by CPDFSignaturePermissions
     * @return Return true: Write signature successfully. Return false: Write signature failed.
*/
- (BOOL)writeSignatureToURL:(NSURL *_Nonnull)url
                 withWidget:(CPDFSignatureWidgetAnnotation *_Nonnull)widget
                 PKCS12Cert:(NSString *_Nonnull)path
                   password:(NSString *_Nonnull)password
                   location:(NSString *_Nullable)location
                     reason:(NSString *_Nullable)reason
                isSetSignAp:(BOOL)isSetSignAp
                permissions:(CPDFSignaturePermissions)permissions;

/**
     * Add a signature to a document, optionally timestamping it through an RFC 3161 TSA.
     *
     * @param url Save path for the signature file.
     * @param widget Signature widget.
     * @param path Certificate file path.
     * @param password Certificate file password
     * @param location The hostname or physical location of the CPU which was used to sign the document.
     * @param reason Signature reason.
     * @param isSetSignAp Whether to set dynamic appearance
     * @param permissions Modify permission type. See more types by CPDFSignaturePermissions
     * @param tsaClient The timestamp transport. Pass `nil` to sign without a timestamp,
     *        which is what the variant without this parameter does. Use
     *        `CPDFURLSessionTSAClient` unless you have a reason not to — it keeps the
     *        request inside `NSURLSession` and therefore inside App Transport Security
     *        and the system proxy configuration.
     * @return Return true: Write signature successfully. Return false: Write signature failed.
     *
     * @warning `tsaClient` is called back **synchronously, on the framework's task queue**
     * while the signature is being built. See `CPDFTSAClient`.
*/
- (BOOL)writeSignatureToURL:(NSURL *_Nonnull)url
                 withWidget:(CPDFSignatureWidgetAnnotation *_Nonnull)widget
                 PKCS12Cert:(NSString *_Nonnull)path
                   password:(NSString *_Nonnull)password
                   location:(NSString *_Nullable)location
                     reason:(NSString *_Nullable)reason
                isSetSignAp:(BOOL)isSetSignAp
                permissions:(CPDFSignaturePermissions)permissions
                  tsaClient:(nullable id<CPDFTSAClient>)tsaClient;

#pragma mark - Pages

/**
 * The number of pages in the document.
 */
@property (nonatomic,readonly) NSUInteger pageCount;

/**
 * Returns the page size at the specified index number.
 *
 * @discussion Indexes are zero based. This method raises an exception if index is out of bounds.
 */
- (CGSize)pageSizeAtIndex:(NSUInteger)index;

/**
 * Returns a CPDFPage object representing the page at index.
 *
 * @discussion Indexes are zero based. This method raises an exception if index is out of bounds.
 */
- (CPDFPage *)pageAtIndex:(NSUInteger)index;

/**
 * Gets the index number for the specified page.
 *
 * @discussion Given a CPDFPage, returns the pages index within the document. Indices are zero-based.
 */
- (NSUInteger)indexForPage:(CPDFPage *)page;

/**
 * Inserts a blank page at the specified index point.
 *
 * @discussion Indexes are zero based. The index must lie within bounds, or be equal to the length of bounds.
 */
- (BOOL)insertPage:(CGSize)pageSize atIndex:(NSUInteger)index;
/**
 * Inserts a blank page with image at the specified index point.
 *
 * @discussion Indexes are zero based. The index must lie within bounds, or be equal to the length of bounds.
 */
- (BOOL)insertPage:(CGSize)pageSize withImage:(NSString *)imagePath atIndex:(NSUInteger)index;
/**
 * Removes page(s) at the specified index set.
 */
- (BOOL)removePageAtIndexSet:(NSIndexSet *)indexSet;
/**
 * Move one page to another.
 *
 * @discussion This method raises an exception if either index value is out of bounds.
 */
- (BOOL)movePageAtIndex:(NSUInteger)indexA withPageAtIndex:(NSUInteger)indexB;
/**
 * Exchanges one page with another.
 *
 * @discussion This method raises an exception if either index value is out of bounds.
 */
- (BOOL)exchangePageAtIndex:(NSUInteger)indexA withPageAtIndex:(NSUInteger)indexB;
/**
 * Import page(s) from another document at the specified index point.
 *
 * @discussion This method raises an exception if either index value is out of bounds.
 */
- (BOOL)importPages:(NSIndexSet *)indexSet fromDocument:(CPDFDocument *)document atIndex:(NSUInteger)index;

/**
 * Adds a page from another document at the specified index.
 *
 * @param page The source page to add (must be from a different document).
 * @param index The zero-based index at which to insert the page.
 * @return YES if the page was added successfully, NO otherwise.
 *
 * @discussion This method uses the underlying Document::AddPage API to insert
 *             a page from another document without requiring PDFPage copying.
 *             The index must be within bounds (0 to pageCount).
 */
- (BOOL)addPage:(CPDFPage *)page atIndex:(NSUInteger)index;

- (CPDFKitPlatformImage *_Nullable)exportImageWithPages:(NSIndexSet *_Nonnull)indexSet maxImageSize:(NSUInteger)maxImageSize pageDrawRectOptions:(CPDFPageDrawRectOptions *)pageDrawRectOptions;

/**
 * Renders zero-based page indexes in the given order, including repeated pages.
 * The drawing scale must be a positive integer representable by a signed 32-bit value.
 * Returns nil for an empty list, invalid arguments, or a rendering failure.
 * maxImageSize limits the merged bitmap at four bytes per pixel. On iOS the output
 * keeps those pixel dimensions regardless of the screen scale. This is not a limit
 * on total memory used during rendering.
 */
- (nullable CPDFKitPlatformImage *)exportImageWithOrderedPageIndexes:(NSArray<NSNumber *> *)pageIndexes
                                                         maxImageSize:(NSUInteger)maxImageSize
                                                  pageDrawRectOptions:(CPDFPageDrawRectOptions *)pageDrawRectOptions;

/**
 * Retrieve the page data
 */
- (void)refreshPageData;
#pragma mark - Annotations

/**
 * Export annotation to XFDF document.
 */
- (BOOL)exportAnnotationToXFDFPath:(NSString *)xfdfPath;
/**
 * Import annotations from XFDF document.
 */
- (BOOL)importAnnotationFromXFDFPath:(NSString *)xfdfPath;
/**
 * Exports annotations as XFDF data in memory.
 *
 * @discussion Produces the same content as exportAnnotationToXFDFPath: without writing a file. Returns nil on failure.
 */
- (NSData *_Nullable)exportAnnotationToXFDFData;
/**
 * Imports annotations from XFDF data in memory.
 *
 * @discussion Equivalent to importAnnotationFromXFDFPath: for data that is not stored in a file.
 */
- (BOOL)importAnnotationFromXFDFData:(NSData *_Nonnull)xfdfData;

/**
 * Export annotations (a multi-selection is supported) to an XFDF or FDF file.
 *
 * @param annotations The annotations to export, all of which must belong to this document. A single-element
 *                    array exports a single annotation.
 * @param path The output file path. An existing file is overwritten.
 * @param format The output format.
 * @param error On failure, populated with a CPDFXFDFErrorDomain error.
 * @return YES if the file was written, NO otherwise.
 *
 * @discussion Every usable annotation is written into one XFDF/FDF document; the rest of the document (other
 *             annotations and all form fields) is not included. Entries that are nil, removed, outside this
 *             document or form field widgets are skipped, and an annotation listed more than once is written
 *             once. An empty list, or a list without any usable annotation, fails with
 *             CPDFXFDFErrorAnnotationNotExist. Form field widgets are exported with
 *             -exportWidgets:toXFDFPath:format:error: instead, because they are written as fields rather than
 *             as annotations.
 */
- (BOOL)exportAnnotations:(NSArray<CPDFAnnotation *> * _Nullable)annotations
              toXFDFPath:(NSString * _Nullable)path
                   format:(CPDFXFDFFormat)format
                    error:(NSError * _Nullable * _Nullable)error;

/**
 * Export annotations (a multi-selection is supported) to in-memory XFDF or FDF data.
 *
 * @param annotations The annotations to export, all of which must belong to this document.
 * @param format The output format.
 * @param error On failure, populated with a CPDFXFDFErrorDomain error.
 * @return The exported data, or nil on failure. FDF data may contain binary content; do not treat it as a C string.
 *
 * @discussion See -exportAnnotations:toXFDFPath:format:error: for the exported content and the skipping rules.
 */
- (NSData * _Nullable)exportAnnotationsData:(NSArray<CPDFAnnotation *> * _Nullable)annotations
                                     format:(CPDFXFDFFormat)format
                                      error:(NSError * _Nullable * _Nullable)error;

/**
 * Remove all signatures.
 */
- (BOOL)removeAllSignature;

/**
 * A Boolean value indicating whether the document contains annotations.
 */
- (BOOL)hasAnnotations;

#pragma mark - Form

/**
 * Export form to XFDF document.
 */
- (BOOL)exportToXFDFPath:(NSString *)xfdfPath;
/**
 * Import form from XFDF document.
 */
- (BOOL)importFormFromXFDFPath:(NSString *)xfdfPath;
/**
 * Exports form field data as XFDF data in memory.
 *
 * @discussion Produces the same content as exportToXFDFPath: without writing a file. Returns nil on failure.
 */
- (NSData *_Nullable)exportFormToXFDFData;
/**
 * Imports form field data from XFDF data in memory.
 *
 * @discussion Equivalent to importFormFromXFDFPath: for data that is not stored in a file.
 */
- (BOOL)importFormFromXFDFData:(NSData *_Nonnull)xfdfData;

/**
 * Export form field widgets (a multi-selection is supported) to an XFDF or FDF file.
 *
 * @param widgets The form field widgets to export, all of which must belong to this document. A single-element
 *                array exports a single form field.
 * @param path The output file path. An existing file is overwritten.
 * @param format The output format.
 * @param error On failure, populated with a CPDFXFDFErrorDomain error.
 * @return YES if the file was written, NO otherwise.
 *
 * @discussion Every usable widget is written as a standard XFDF/FDF field (name and value) into one document;
 *             the rest of the document is not included. Entries that are nil, removed, outside this document or
 *             not widgets are skipped; widgets of the same field (same field name, e.g. the buttons of a radio
 *             group) produce one field entry, and a widget listed more than once is written once. An empty list,
 *             or a list without any usable widget, fails with CPDFXFDFErrorWidgetNotExist.
 */
- (BOOL)exportWidgets:(NSArray<CPDFWidgetAnnotation *> * _Nullable)widgets
          toXFDFPath:(NSString * _Nullable)path
               format:(CPDFXFDFFormat)format
                error:(NSError * _Nullable * _Nullable)error;

/**
 * Export form field widgets (a multi-selection is supported) to in-memory XFDF or FDF data.
 *
 * @param widgets The form field widgets to export, all of which must belong to this document.
 * @param format The output format.
 * @param error On failure, populated with a CPDFXFDFErrorDomain error.
 * @return The exported data, or nil on failure. FDF data may contain binary content; do not treat it as a C string.
 *
 * @discussion See -exportWidgets:toXFDFPath:format:error: for the exported content and the skipping rules.
 */
- (NSData * _Nullable)exportWidgetsData:(NSArray<CPDFWidgetAnnotation *> * _Nullable)widgets
                                 format:(CPDFXFDFFormat)format
                                  error:(NSError * _Nullable * _Nullable)error;

/**
 * Export form field widgets using the custom widget representation to an XFDF or FDF file.
 *
 * @param widgets The form field widgets to export, all of which must belong to this document. A multi-selection
 *                is supported, and a single-element array exports a single form field.
 * @param path The output file path. An existing file is overwritten.
 * @param format The output format.
 * @param error On failure, populated with a CPDFXFDFErrorDomain error.
 * @return YES if the file was written, NO otherwise.
 *
 * @discussion Unlike -exportWidgets:toXFDFPath:format:error:, which writes one standard field entry per field,
 *             every widget is written as its own custom widget entry, so a field made of several widgets (for
 *             example the buttons of a radio group) keeps all of its widgets. This is the widget-selection
 *             counterpart of -exportCustomWidget:toXFDFPath:error: (which exports by field name), and pairs with
 *             -importCustomWidgetFromXFDFPath:error:. Entries that
 *             are nil, removed, outside this document or not widgets are skipped, and a widget listed more than
 *             once is written once. An empty list, or a list without any usable widget, fails with
 *             CPDFXFDFErrorWidgetNotExist.
 */
- (BOOL)exportCustomWidgets:(NSArray<CPDFWidgetAnnotation *> * _Nullable)widgets
                toXFDFPath:(NSString * _Nullable)path
                     format:(CPDFXFDFFormat)format
                      error:(NSError * _Nullable * _Nullable)error;

/**
 * Export form field widgets using the custom widget representation to in-memory XFDF or FDF data.
 *
 * @param widgets The form field widgets to export, all of which must belong to this document.
 * @param format The output format.
 * @param error On failure, populated with a CPDFXFDFErrorDomain error.
 * @return The exported data, or nil on failure. FDF data may contain binary content; do not treat it as a C string.
 *
 * @discussion See -exportCustomWidgets:toXFDFPath:format:error: for the exported content and the skipping rules.
 */
- (NSData * _Nullable)exportCustomWidgetsData:(NSArray<CPDFWidgetAnnotation *> * _Nullable)widgets
                                       format:(CPDFXFDFFormat)format
                                        error:(NSError * _Nullable * _Nullable)error;

/**
 * Reset all forms in PDF document.
 */
- (void)resetForm;

#pragma mark - Extract

/**
 * Extract image at the specified index set.
 */
- (NSUInteger)extractImageFromPages:(NSIndexSet *)indexSet toPath:(NSString *)path;

/**
 * Cancels a extract initiated with extractImageFromPages:toPath:.
 */
- (void)cancelExtractImage;

#pragma mark - Summary

- (NSString *)summaryHTML;

#pragma mark - PDF/Convert

- (CPDFConvertLauguage)convertLauguage;

- (CPDFStandardMode *_Nonnull)standardType;

- (BOOL)writeStandardPDFToFilePath:(NSString * _Nonnull)saveFilePath
                          withType:(CPDFStandardMode *_Nonnull)type
                       iccFilePath:(NSString * _Nullable)iccFilePath
                      withUAConfig:(CPDFUAConfig* _Nullable)pdfUAConfig
                  isSaveFontSubset:(BOOL)isSaveFontSubset;

/**
 * Converts the document to a PDF standard, reporting why the conversion failed.
 *
 * @discussion Behaves exactly like writeStandardPDFToFilePath:withType:iccFilePath:withUAConfig:isSaveFontSubset:
 * but, on failure, populates `error` with a CPDFStandardConversionErrorDomain error
 * instead of returning a bare NO. The reason is carried in NSLocalizedFailureReasonErrorKey:
 * it comes from the core library for conversion failures, and from the wrapper for invalid
 * input (empty path, missing destination directory, locked document, empty PDF/UA title)
 * and for failures outside the core call.
 *
 * @param type The target standard. Must be one of the combinations listed on CPDFStandardMode.
 * @param error On return, the reason the conversion failed. Pass NULL if not needed.
 */
- (BOOL)writeStandardPDFToFilePath:(NSString * _Nonnull)saveFilePath
                          withType:(CPDFStandardMode *_Nonnull)type
                       iccFilePath:(NSString * _Nullable)iccFilePath
                      withUAConfig:(CPDFUAConfig* _Nullable)pdfUAConfig
                  isSaveFontSubset:(BOOL)isSaveFontSubset
                             error:(NSError * _Nullable * _Nullable)error;

/**
 * Converts the document to a PDF standard, including ZUGFeRD / Factur-X e-invoices.
 *
 * @discussion Behaves exactly like writeStandardPDFToFilePath:withType:iccFilePath:withUAConfig:isSaveFontSubset:error:
 * (which forwards here with a nil zugferdConfig), and additionally accepts the invoice payload of a
 * CPDFStandardFormatZUGFeRD target. A ZUGFeRD output is a PDF/A-3 document with the invoice XML embedded as
 * an associated file (/AFRelationship /Alternative) and the ZUGFeRD / Factur-X XMP extension schema; when
 * iccFilePath is nil the bundled sRGB profile is used as the OutputIntent.
 *
 * @param zugferdConfig Required (with invoice XML) for a CPDFStandardFormatZUGFeRD target, otherwise the call
 * fails with CPDFStandardConversionErrorInvalidInput. Ignored for every other target.
 * @param error On return, the reason the conversion failed. Pass NULL if not needed.
 */
- (BOOL)writeStandardPDFToFilePath:(NSString * _Nonnull)saveFilePath
                          withType:(CPDFStandardMode *_Nonnull)type
                       iccFilePath:(NSString * _Nullable)iccFilePath
                      withUAConfig:(CPDFUAConfig* _Nullable)pdfUAConfig
                     zugferdConfig:(CPDFZUGFeRDConfig * _Nullable)zugferdConfig
                  isSaveFontSubset:(BOOL)isSaveFontSubset
                             error:(NSError * _Nullable * _Nullable)error;

/**
 * Converts the document to a PDF standard using an ICC profile supplied in memory.
 *
 * @discussion Same as writeStandardPDFToFilePath:withType:iccFilePath:withUAConfig:isSaveFontSubset:error:,
 * except that the output intent profile is taken from `iccData` instead of a file, so a profile
 * downloaded or loaded from an asset catalog does not have to be written to disk first.
 * The data is copied; it does not need to outlive the call.
 *
 * @param iccData The ICC profile. nil or empty data uses the same bundled default profile as a nil iccFilePath.
 */
- (BOOL)writeStandardPDFToFilePath:(NSString * _Nonnull)saveFilePath
                          withType:(CPDFStandardMode *_Nonnull)type
                           iccData:(NSData * _Nullable)iccData
                      withUAConfig:(CPDFUAConfig* _Nullable)pdfUAConfig
                  isSaveFontSubset:(BOOL)isSaveFontSubset
                             error:(NSError * _Nullable * _Nullable)error;

/**
 * What the most recent successful writeStandardPDFToFilePath: call on this document removed or altered
 * in the output, e.g. annotations or form fields the target standard does not allow.
 *
 * @discussion Empty when the conversion changed nothing, failed, or has not been run.
 * The source document itself is never modified.
 */
@property (nonatomic,readonly) NSArray<CPDFStandardConversionWarning *> * _Nonnull standardConversionWarnings;

#pragma mark - PDF/Validation

/**
 * Validates the document against a PDF standard.
 *
 * @discussion This is a basic rule check, not a full certification equivalent to a
 * third-party validator. PDF/X, PDF/UA and PDF/VT validation are experimental
 * and may be incomplete.
 *
 * Supported targets (format / typenum / partType):
 *
 *  - PDF/A-1a, 1b                 CPDFStandardFormatPDFA   1       a, b
 *  - PDF/A-2a, 2u, 2b             CPDFStandardFormatPDFA   2       a, u, b
 *  - PDF/A-3a, 3u, 3b             CPDFStandardFormatPDFA   3       a, u, b
 *  - PDF/X-1a, X-3, X-4           CPDFStandardFormatPDFX   1, 3, 4 None
 *  - PDF/X-4p                     CPDFStandardFormatPDFX   4       CPDFPartTypePDF_p
 *  - PDF/X-5g, 5n, 5pg            CPDFStandardFormatPDFX   5       CPDFPartTypePDF_g, _n, _pg
 *  - PDF/E-1, E-2                 CPDFStandardFormatPDFE   1, 2    None
 *  - PDF/UA-1 (any typenum but 2) CPDFStandardFormatPDFUA  1       None
 *  - PDF/UA-2                     CPDFStandardFormatPDFUA  2       None
 *  - PDF/VT                       CPDFStandardFormatPDFVT  ignored None
 *  - ZUGFeRD / Factur-X           CPDFStandardFormatZUGFeRD ignored None
 *
 * PDF/VT checks the VT level the document declares. ZUGFeRD checks the PDF/A-3b declaration, the
 * embedded invoice attachment, the ZUGFeRD / Factur-X XMP metadata and the invoice XML content.
 *
 * @param type The standard to validate against.
 * @param basePath Directory used to resolve externally referenced files. Only used for PDF/X; may be nil.
 * @return The validation result, or nil if the document is not loaded, the document is locked,
 * the target is not supported, or the license does not allow PDF/A conversion.
 */
- (CPDFStandardValidationResult * _Nullable)validateStandardPDFWithType:(CPDFStandardMode * _Nonnull)type
                                                               basePath:(NSString * _Nullable)basePath;

/**
 * Validates the document against a PDF standard with explicit options.
 *
 * @discussion Same targets as -validateStandardPDFWithType:basePath:. PDF/UA with typenum 2 validates
 * against PDF/UA-2; the older method also does, and any other typenum validates against PDF/UA-1.
 * PDF/X-1a, X-3, X-4, PDF/A, PDF/VT and ZUGFeRD keep using the legacy validators, so `options`
 * does not affect them. PDF/X-4p, X-5g, X-5n, X-5pg, PDF/UA and PDF/E use the unified report model
 * and honor `options`. `documentNotSerialised` is also set automatically when -isModified is YES; passing nil options (or using the method without options) keeps the previous behavior and never sets it.
 *
 * @param type The standard to validate against.
 * @param basePath Directory used to resolve externally referenced files. Only used for legacy PDF/X; may be nil.
 * @param options Validation options. nil uses the defaults.
 * @return The validation result, or nil under the same conditions as the method without options.
 */
- (CPDFStandardValidationResult * _Nullable)validateStandardPDFWithType:(CPDFStandardMode * _Nonnull)type
                                                               basePath:(NSString * _Nullable)basePath
                                                                options:(CPDFStandardValidationOptions * _Nullable)options;

#pragma mark - Find

/**
 * Returns a Boolean value indicating whether an asynchronous find operation is in progress.
 */
@property (nonatomic,readonly) BOOL isFinding;

/**
 * Synchronously finds all instances of the specified string in the document.
 *
 * @discussion Each hit gets added to an NSArray object as a CPDFSelection object. If there are no hits, this method returns an empty array.
 * Use this method when the complete search process will be brief and when you don’t need the flexibility or control offered by beginFindString:withOptions:.
 * @see CPDFSearchOptions
 */
- (NSArray<NSArray<CPDFSelection *> *> *)findString:(NSString *)string withOptions:(CPDFSearchOptions)options completionHandler:(void (^_Nullable)(NSInteger currentPageIndex))handler;

/**
 * Asynchronously finds all instances of the specified string in the document.
 *
 * @discussion This method returns immediately. It causes delegate methods to be called when searching begins and ends, on each search hit, and when the search proceeds to a new page.
 * @see CPDFDocumentDelegate
 */
- (void)beginFindString:(NSString *)string withOptions:(CPDFSearchOptions)options;

/**
 * Cancels a search initiated with beginFindString:withOptions:.
 */
- (void)cancelFindString;

/**
 * Synchronously finds all instances of the specified string in the document.
 *
 * @discussion Each hit gets added to an NSArray object as a CPDFSelection object. If there are no hits, this method returns an empty array.
 * Call only in Content Editing
 * @see CPDFSearchOptions
 */
- (NSArray<NSArray<CPDFSelection *> *> *_Nullable)findEditAllPageString:(NSString *_Nonnull)string withOptions:(CPDFSearchOptions)options completionHandler:(void (^_Nullable)(NSInteger currentPageIndex))handler;

/**
 * Synchronously finds all instances of the specified string in the document.
 *
 * @discussion Each hit gets added to an NSArray object as a CPDFSelection object. If there are no hits, this method returns an empty array.
 * @param indexSet A collection of page numbers to search
 * Call only in Content Editing
 * @see CPDFSearchOptions
 */
- (NSArray<NSArray<CPDFSelection *> *> *_Nullable)findEditFindPages:(NSIndexSet *_Nonnull)indexSet withString:(NSString *_Nonnull)string withOptions:(CPDFSearchOptions)options;

/**
 * Synchronously finds all instances of the specified string in the document.
 *
 * @discussion Each hit gets added to an NSArray object as a CPDFSelection object. If there are no hits, this method returns an empty array.
 * @param currentPage Which page to start with
 * Call only in Content Editing
 * @see CPDFSearchOptions
 */
- (NSArray<NSArray<CPDFSelection *> *> *_Nullable)startFindEditTextFromPage:(CPDFPage *_Nullable)currentPage withString:(NSString *_Nonnull)string options:(CPDFSearchOptions)options;

/**
 * Search result
 * Call only in Content Editing
 */
- (NSArray<NSArray<CPDFSelection *> *> *_Nullable)findEditSelections;

/**
 * Previous result
 * Call only in Content Editing
 */
- (CPDFSelection *_Nullable)findForwardEditText;

/**
 * Next result
 * Call only in Content Editing
 */
- (CPDFSelection *_Nullable)findBackwordEditText;

/**
 * Cancels a search initiated with findEditFindPages:
 * Call only in Content Editing
 */
- (void)cancelFindEditString;

/**
 * Replace the content edit by specifying selection
 * param selection Replaces the specified selection
 * param searchString Searched character
 * param replaceString Replace character; nil or an empty string deletes the matched text
 * get newSelection The replacement results in a new selection
 *
 * @discussion If the selection is outdated (the page was edited, undone or redone, or searched again since),
 * the page is searched again and the result at the same position in the page's results is replaced.
 * Returns NO when that result cannot be replaced (see CPDFSelection.isReplaceable) or the replacement fails.
 * Each successful call records one Undo step on the page.
 * @see CPDFSearchOptions
 */
- (BOOL)replaceWithSelection:(CPDFSelection *_Nonnull)selection searchString:(NSString *_Nonnull)searchString toReplaceString:(NSString *_Nullable)replaceString completionHandler:(void (^_Nullable)(CPDFSelection * _Nullable newSelection))handler;

#if TARGET_OS_IPHONE
/**
 * Whether -replaceWithSelection:searchString:toReplaceString:completionHandler: moves on to the next search result
 * after a successful replacement.
 *
 * @discussion NO (the default) keeps the existing behavior: the completion handler receives the replaced text
 * (nil when the text was deleted). YES advances the search cursor as -findBackwordEditText does and passes that
 * next result to the completion handler instead (nil when no result is left); it is the result
 * -findBackwordEditText would have returned right after the replacement. Use it to select the next match after
 * each replacement. The Android SDK (CPDFEditTextSearchReplace.selectNextAfterReplace) defaults to YES; iOS
 * defaults to NO for compatibility.
 * Call only in Content Editing.
 */
@property (nonatomic, assign) BOOL selectNextAfterReplace;
#endif

/**
 * Replace all search results
 * Call only in Content Editing
 *
 * @discussion Every page is searched again and replaced on its own, with one Undo step per page; this is not a
 * document-wide transaction. Results that are not replaceable (see CPDFSelection.isReplaceable) are skipped, and a
 * page the replacement is rejected for is left unchanged while the other pages are still replaced.
 * nil or an empty replaceString deletes the matched text.
 * Returns NO if the arguments are invalid, or if replaceable results were found but none could be replaced;
 * YES otherwise, including when there is nothing to replace.
 */
- (BOOL)replaceAllEditTextWithString:(NSString *_Nonnull)string toReplaceString:(NSString *_Nullable)replaceString;


#pragma mark - Redact

/**
 * Applies redaction annotations in the document.
 */
- (void)applyRedactions;

#pragma mark - Redaction workflow

/**
 * The redaction workflow is: find text (-findTextForRedaction:options:error:), review the matches,
 * mark them (-markRedactionsForMatches:style:coveredRegionRatio:, or create a CPDFRedactAnnotation
 * yourself for an arbitrary area, see below), apply (-applyMarkedRedactions), save, and verify.
 *
 * - Pending Redact annotations are only marks: until they are applied the content under them is
 *   still in the file and can be extracted.
 * - To redact an arbitrary area, create the mark with the existing annotation API:
 *   -[CPDFAnnotation initWithPage:] on CPDFRedactAnnotation, set bounds / quadrilateralPoints /
 *   interiorColor / borderColor / overlayText, then -[CPDFPage updateAndAddAnnotation:].
 * - After applying, save with -writeToURL:isSaveFontSubset: to a new URL. It rewrites the whole
 *   file (non-incremental) so no unredacted bytes remain — except for a document carrying a
 *   completed digital signature, which it saves incrementally and therefore keeps the original
 *   bytes; do not use it to publish a redacted signed document.
 * - If applying fails on some pages (CPDFRedactApplyResult.success is NO), the operation is not
 *   transactional: discard the in-memory document instead of saving it.
 * - -verifyNoTextForRedaction:options:remainingMatches:error: only proves that text extraction no
 *   longer finds the text; it does not inspect attachments, metadata, bookmarks, form values or
 *   other places the data may also exist.
 */

/**
 * The ECMAScript regular expression for a common kind of sensitive data. Use it with
 * CPDFRedactTextMatchModeRegex.
 */
+ (NSString * _Nonnull)regexPatternForCommonPattern:(CPDFRedactCommonPattern)pattern;

/**
 * Finds text to redact without modifying the document.
 *
 * @param text     Literal text or regular expression, depending on options.mode.
 * @param options  Search options; nil uses the defaults of CPDFRedactSearchOptions.
 * @param error    Set when nil is returned, e.g. CPDFRedactErrorSearchFailed for an invalid
 *                 regular expression (NSLocalizedFailureReasonErrorKey has the core message).
 * @return The matches in page order, an empty array when nothing matches, or nil on failure.
 */
- (NSArray<CPDFRedactTextMatch *> * _Nullable)findTextForRedaction:(NSString * _Nonnull)text
                                                           options:(CPDFRedactSearchOptions * _Nullable)options
                                                             error:(NSError * _Nullable * _Nullable)error;

/**
 * Converts reviewed matches into pending Redact annotations. Content is not removed until
 * -applyMarkedRedactions is called.
 *
 * @param matches  Matches returned by -findTextForRedaction:options:error: for this document.
 * @param style    Appearance of the created annotations; nil uses the defaults of CPDFRedactMarkStyle.
 * @param ratio    Passed to the core as covered_region_ratio: a candidate region covered by an
 *                 earlier candidate by at least this fraction is skipped; 1.0 skips only fully
 *                 covered regions. Must be in (0, 1]; any other value (including 0 and NaN)
 *                 creates no annotations and returns an empty array. Pass 1.0 unless you need
 *                 otherwise. Duplicates within one call are skipped; Redact annotations that
 *                 already exist on the page are not reliably taken into account, so avoid marking
 *                 the same matches twice.
 * @return The created annotations, in page annotation order (not necessarily the order of
 *         matches); they are also added to the annotations of their pages.
 */
- (NSArray<CPDFRedactAnnotation *> * _Nonnull)markRedactionsForMatches:(NSArray<CPDFRedactTextMatch *> * _Nonnull)matches
                                                                 style:(CPDFRedactMarkStyle * _Nullable)style
                                                    coveredRegionRatio:(CGFloat)ratio;

/**
 * Adds a pending Redact annotation over an arbitrary area of a page. Content is not removed until
 * -applyMarkedRedactions is called.
 *
 * @param rect       The area in PDF page space (points, origin at the bottom left, like
 *                   -[CPDFPage bounds] and annotation bounds). It is standardized; it must be
 *                   finite and not empty.
 * @param pageIndex  Zero-based index of the page.
 * @param style      Appearance of the annotation; nil uses the defaults of CPDFRedactMarkStyle.
 * @param error      Set when nil is returned: CPDFRedactErrorNotAllowed (license),
 *                   CPDFRedactErrorInvalidArgument (document not open, page index or rect invalid)
 *                   or CPDFRedactErrorMarkFailed (the core did not create the annotation, or
 *                   created it but it could not be wrapped; see that code before retrying).
 * @return The created annotation, which is also appended to the annotations of its page, or nil.
 */
- (CPDFRedactAnnotation * _Nullable)addRedactionRegion:(CGRect)rect
                                           atPageIndex:(NSInteger)pageIndex
                                                 style:(CPDFRedactMarkStyle * _Nullable)style
                                                 error:(NSError * _Nullable * _Nullable)error;

/**
 * Permanently applies every pending Redact annotation in the document and removes those
 * annotations. Unlike -applyRedactions this reports per-page failures. See the workflow notes
 * above for how to save the result.
 */
- (CPDFRedactApplyResult * _Nonnull)applyMarkedRedactions;

/**
 * Checks that text extraction no longer finds the text, typically on the saved and reopened file.
 *
 * @param remaining  Receives the matches still found (empty when clean). Optional.
 * @param error      Set when the search itself failed (see -findTextForRedaction:options:error:).
 * @return YES when the search succeeded and found nothing.
 */
- (BOOL)verifyNoTextForRedaction:(NSString * _Nonnull)text
                         options:(CPDFRedactSearchOptions * _Nullable)options
                remainingMatches:(NSArray<CPDFRedactTextMatch *> * _Nullable * _Nullable)remaining
                           error:(NSError * _Nullable * _Nullable)error;

@end

#pragma mark - Attachments (Document-level embedded files)

@class CPDFAttachment;

/**
 * Document-level file attachments, i.e. the entries of the document's /EmbeddedFiles name tree.
 *
 * @discussion Attachments are ordered by name in the PDF name tree, so adding or removing an
 * attachment can shift the indexes of the others. Re-fetch `attachments` after any add/remove.
 */
@interface CPDFDocument (Attachment)

/**
 * The number of document-level attachments.
 */
@property (nonatomic, readonly) NSUInteger attachmentCount;

/**
 * Returns all document-level attachments, in index order.
 */
- (NSArray<CPDFAttachment *> *_Nonnull)attachments;

/**
 * Returns the attachment at the specified index, or nil if the index is out of bounds.
 *
 * @discussion Indexes are zero based.
 */
- (CPDFAttachment *_Nullable)attachmentAtIndex:(NSUInteger)index;

/**
 * Embeds a file from disk as a document-level attachment.
 *
 * @param path The full path of the file to embed. Must be an existing, readable regular file.
 * @param name The attachment file name. If nil or empty, `path.lastPathComponent` is used.
 * @return The new attachment, or nil if failed (e.g. invalid path, or an attachment with the same name already exists).
 */
- (CPDFAttachment *_Nullable)addAttachmentWithPath:(NSString *_Nonnull)path name:(NSString *_Nullable)name;

/**
 * Embeds in-memory data as a document-level attachment.
 *
 * @param data The file content.
 * @param name The attachment file name. Must not be empty.
 * @return The new attachment, or nil if failed (e.g. an attachment with the same name already exists).
 */
- (CPDFAttachment *_Nullable)addAttachmentWithData:(NSData *_Nonnull)data name:(NSString *_Nonnull)name;

/**
 * Removes the attachment at the specified index.
 *
 * @discussion Indexes are zero based. The indexes of the following attachments shift down by one.
 * @return YES if succeeded; NO if the index is out of bounds or the removal failed.
 */
- (BOOL)removeAttachmentAtIndex:(NSUInteger)index;

/**
 * Removes the specified attachment. On success the attachment object becomes invalid.
 *
 * @return YES if succeeded; NO if the attachment does not belong to this document or the removal failed.
 */
- (BOOL)removeAttachment:(CPDFAttachment *_Nonnull)attachment;

@end

/**
 * The delegate for the CPDFDocument object.
 */
@protocol CPDFDocumentDelegate <NSObject>

@optional

/**
 * Called when the beginFindString:withOptions: or findString:withOptions: method begins finding.
 */
- (void)documentDidBeginDocumentFind:(CPDFDocument *)document;
/**
 * Called when the beginFindString:withOptions: or findString:withOptions: method returns.
 */
- (void)documentDidEndDocumentFind:(CPDFDocument *)document;
/**
 * Called when a find operation begins working on a new page of a document.
 */
- (void)documentDidBeginPageFind:(CPDFDocument *)document pageAtIndex:(NSUInteger)index;
/**
 * Called when a find operation finishes working on a page in a document.
 */
- (void)documentDidEndPageFind:(CPDFDocument *)document pageAtIndex:(NSUInteger)index;
/**
 * Called when a string match is found in a document.
 *
 * @discussion To determine the string selection found, use the selection.
 */
- (void)documentDidFindMatch:(CPDFSelection *)selection;

@end

@interface CPDFDocument (Deprecated)

- (BOOL)writeSignatureToURL:(NSURL *)url
                 withWidget:(CPDFSignatureWidgetAnnotation *)widget
                 PKCS12Cert:(NSString *)path
                   password:(NSString *)password
                   location:(NSString *)location
                     reason:(NSString *)reason
                permissions:(CPDFSignaturePermissions)permissions DEPRECATED_MSG_ATTRIBUTE("Use writeSignatureToURL:withWidget:PKCS12Cert:location:reason:permissions:");

- (void)writeOptimizeToURL:(NSURL *)url
               withOptions:(NSDictionary<CPDFDocumentOptimizeOption, id> *)options
           progressHandler:(void (^_Nullable)(float cPageIndex, float totalPageIndex))progressHandler
             cancelHandler:(BOOL (^_Nullable)(void))cancelHandler
         completionHandler:(void (^_Nullable)(BOOL finished))completionHandler; DEPRECATED_MSG_ATTRIBUTE("Use writeOptimizeToURL:withOptimizeOptions:progressHandler:cancelHandler:completionHandler:");

- (BOOL)writeOptimizeToURL:(NSURL *)url withOptions:(NSDictionary<CPDFDocumentOptimizeOption, id> *)options DEPRECATED_MSG_ATTRIBUTE("Use writeOptimizeToURL:withOptions:progressHandler:cancelHandler:completionHandler:");

- (BOOL)writeToURL:(NSURL *)url DEPRECATED_MSG_ATTRIBUTE("Use writeToURL:isSaveFontSubset:");

- (BOOL)writeToURL:(NSURL *)url withOptions:(NSDictionary<CPDFDocumentWriteOption, id> *)options DEPRECATED_MSG_ATTRIBUTE("Use writeToURL:withOptions:isSaveFontSubset:");

- (BOOL)writeFlattenToURL:(NSURL *)url DEPRECATED_MSG_ATTRIBUTE("Use writeFlattenToURL:isSaveFontSubset:");

- (BOOL)writeContentToURL:(NSURL *)url DEPRECATED_MSG_ATTRIBUTE("Use writeContentToURL:isSaveFontSubset:");

- (BOOL)writeDecryptToURL:(NSURL *)url DEPRECATED_MSG_ATTRIBUTE("Use writeDecryptToURL:isSaveFontSubset:");

- (BOOL)writePDFAToURL:(NSURL *)url withType:(CPDFType)type DEPRECATED_MSG_ATTRIBUTE("Use writePDFAToURL:withType:isSaveFontSubset:");


- (NSArray<NSArray<CPDFSelection *> *> *)findString:(NSString *)string withOptions:(CPDFSearchOptions)options DEPRECATED_MSG_ATTRIBUTE("Use findString:withOptions:completionHandler:");

- (void)findEditString:(NSString *)string withOptions:(CPDFSearchOptions)options DEPRECATED_MSG_ATTRIBUTE("Use findEditAllPageString:withOptions:");

- (void)findEditString:(NSString *)string findPages:(NSIndexSet *)indexSet withOptions:(CPDFSearchOptions)options DEPRECATED_MSG_ATTRIBUTE("Use findEditFindPages:withString:withOptions:");

- (CPDFSelection *)startFindEditTextWithCurrentPage:(CPDFPage *)currentPage withString:(NSString *)string withOptions:(CPDFSearchOptions)options DEPRECATED_MSG_ATTRIBUTE("Use startFindEditTextFromPage:withString:options:");

- (CPDFSelection *)findNextEditTextWithLastlection:(CPDFSelection *)lastSelection withString:(NSString *)string withOptions:(CPDFSearchOptions)options DEPRECATED_MSG_ATTRIBUTE("Use findBackwordEditText:");

- (CPDFSelection *)findPrevEditTextWithLastlection:(CPDFSelection *)lastSelection withString:(NSString *)string withOptions:(CPDFSearchOptions)options DEPRECATED_MSG_ATTRIBUTE("Use findForwardEditText:");

/**
 * Gets PDF/A conformance levels.
 *
 * @see CPDFType
 */
- (CPDFType)type DEPRECATED_MSG_ATTRIBUTE("Use standardType");

/**
 * Converts existing PDF files to PDF/A compliant documents, including PDF/A-1a and PDF/A-1b only.
 *
 * @discussion The conversion option analyzes the content of existing PDF files and performs a sequence of modifications in order to produce a PDF/A compliant document.
 * Features that are not suitable for long-term archiving (such as encryption, obsolete compression schemes, missing fonts, or device-dependent color) are replaced with their PDF/A compliant equivalents.
 * Because the conversion process applies only necessary changes to the source file, the information loss is minimal.
 * @see CPDFType
 */
- (BOOL)writePDFAToURL:(NSURL *)url withType:(CPDFType)type isSaveFontSubset:(BOOL)isSaveFontSubset DEPRECATED_MSG_ATTRIBUTE("Use writeStandardPDFToFilePath:withType:iccFilePath:withUAConfig:isSaveFontSubset:");

@end

NS_ASSUME_NONNULL_BEGIN

/**
 * Page insertion with page objects / images, image extraction and custom-widget XFDF.
 */
@interface CPDFDocument (PageObjects)

/**
 * Inserts a copy of the given page at the specified index.
 *
 * @param page  The page to insert. A page of another document is imported as with -importPages:fromDocument:atIndex:.
 * @param index Zero-based index, 0 to pageCount.
 * @return YES if the page was inserted; NO if the page is nil, the index is out of range or the Editor Page license is missing.
 */
- (BOOL)insertPageObject:(nullable CPDFPage *)page atIndex:(NSUInteger)index;

/**
 * Inserts a new page of the given size that shows the image, at the specified index.
 *
 * @param size  Page size in points; both sides must be positive.
 * @param image The image to place on the page.
 * @param index Zero-based index, 0 to pageCount.
 * @return YES if the page was inserted; NO on invalid arguments, failure or a missing Editor Page license.
 */
- (BOOL)insertPage:(CGSize)size withImageObject:(nullable CPDFKitPlatformImage *)image atIndex:(NSUInteger)index;

/**
 * Extracts the images of the given pages (all pages if indexSet is nil) into a folder.
 *
 * @param indexSet Zero-based page indexes; all of them must be inside the document, otherwise nothing is extracted.
 * @param path     Destination folder (created if missing).
 * @param progress Optional block returning the file name (without extension) for each image.
 * @return The number of extracted images; 0 on invalid arguments or a missing Editor Extract license.
 */
- (NSUInteger)extractImageFromPages:(nullable NSIndexSet *)indexSet toPath:(NSString *)path progress:(nullable NSString * _Nullable (^)(NSInteger pageIndex, NSInteger imageIndex, NSInteger index))progress;

/**
 * Exports the form fields with the given names as custom widgets to an XFDF file.
 *
 * @discussion Requires the form XFDF license. To export a chosen set of widget objects instead of field names, see
 *             -exportCustomWidgets:toXFDFPath:format:error:.
 *
 * @param fieldNames Field names to export.
 * @param xfdfPath   Destination file path.
 * @param error      On failure, an error in CPDFXFDFErrorDomain (for example CPDFXFDFErrorFeatureNotLicensed).
 */
- (BOOL)exportCustomWidget:(nullable NSArray<NSString *> *)fieldNames toXFDFPath:(NSString *)xfdfPath error:(NSError * _Nullable * _Nullable)error;

/**
 * Imports custom widgets from an XFDF file and reloads the annotation list of every page.
 *
 * @discussion Requires the form XFDF license. Existing annotations are kept; the annotation objects of every page are
 *             recreated, so objects obtained before the call should be fetched again.
 *
 * @param xfdfPath Source file path.
 * @param error    On failure, an error in CPDFXFDFErrorDomain.
 */
- (BOOL)importCustomWidgetFromXFDFPath:(NSString *)xfdfPath error:(NSError * _Nullable * _Nullable)error;

@end

NS_ASSUME_NONNULL_END

#if TARGET_OS_IPHONE

NS_ASSUME_NONNULL_BEGIN

/**
 * Color separation (output preview) at document level.
 */
@interface CPDFDocument (Separation)

/**
 * Returns the separation (spot) colors used by the document, in the order reported by the core library.
 *
 * @discussion Each entry has the keys @"name" (NSString, the colorant name) and @"color" (CPDFKitPlatformColor, its RGB preview color).
 * Requires the Separation license; returns an empty array without it. Use with -[CPDFPage loadSeparationWithICCData:] for output preview.
 *
 * Known core issue (PSO-IF-30): the preview color of spot colorants is always black (RGB 0,0,0); only the CMYK process
 * colors have a usable preview color. Names and order are correct.
 */
- (NSArray<NSDictionary<NSString *, id> *> *)separationColors;

@end

NS_ASSUME_NONNULL_END

#endif

#if TARGET_OS_IPHONE

NS_ASSUME_NONNULL_BEGIN

/**
 * Page ranges, trailer IDs, password fields, incremental save state and stream output.
 */
@interface CPDFDocument (Parity)

/**
 * Parses a one-based page range string, such as @"1,3,5-7", into zero-based page indexes.
 *
 * @discussion Pages are separated by commas; a range is two page numbers joined by a hyphen, first page first.
 * Spaces around numbers are allowed. An empty string (or one made only of spaces) means all pages.
 * Returns nil when the string is invalid: a page number of 0 or beyond the page count, a descending or open range
 * (@"3-1", @"2-", @"-2"), or anything else that is not a page number. Repeated pages appear once.
 * Example: @"1,3-4" returns the indexes 0, 2 and 3.
 *
 * C++: pso::pdf::Document::GetPageNumbers(std::string_view) (pso/pdf/document.h:688).
 */
- (nullable NSIndexSet *)pageIndexesForPageRange:(NSString *)pageRange;

/**
 * The first trailer ID (the permanent identifier of the file), as 32 hexadecimal characters
 * without angle brackets, for example @"EA1A55D045E0405B6EA4B52E7DB806B0".
 *
 * @discussion nil when the document has no /ID array in its trailer. An ID stored as a literal string in the
 * file is returned hex encoded as well, so its length can differ from 32 characters.
 */
@property (nonatomic, readonly, nullable) NSString *trailerID1;

/**
 * The second trailer ID (the identifier of the current revision) as it was read from the file, as hexadecimal
 * characters without angle brackets.
 *
 * @discussion nil when the document has no /ID array. It does not change when -setTrailerID2: is called or the
 * document is saved; open the saved file again to read the new value. See pendingTrailerID2.
 */
@property (nonatomic, readonly, nullable) NSString *trailerID2;

/**
 * The value set with -setTrailerID2: that the next save will write, without angle brackets, or nil when
 * -setTrailerID2: has not been called.
 *
 * @discussion The pending value is not cleared by saving: every later save writes it again until another value
 * is set.
 */
@property (nonatomic, readonly, nullable) NSString *pendingTrailerID2;

/**
 * Sets the second trailer ID written by the next save.
 *
 * @discussion Pass exactly 32 hexadecimal characters (16 bytes) without angle brackets; the case is kept.
 * The value is written by the save methods that rewrite or append to the file: -writeToURL:isSaveFontSubset:,
 * -writeToURL:withOptions:isSaveFontSubset: and the other non-optimizing save methods. Compression and
 * optimization (the writeOptimizeTo... methods) generate their own ID and do not write it.
 * trailerID2 keeps returning the value read from the file; pendingTrailerID2 returns the value set here.
 *
 * C++: pso::pdf::Document::SetTrailerID2(const std::string&) (pso/pdf/document.h:896).
 * @return YES if the value was accepted; NO if it is not 32 hexadecimal characters (for example when it
 * includes angle brackets) or no document is loaded.
 */
- (BOOL)setTrailerID2:(NSString *)trailerID2;

/**
 * Whether the document can be saved as an incremental update of the file it was opened from.
 *
 * @discussion YES when the core library allows an incremental update and the document was opened from a file
 * that still exists. -writeToURL:isSaveFontSubset: uses an incremental update only when this is YES and the document
 * contains a completed (signed) signature, so the signed bytes survive; otherwise it rewrites the whole file.
 * Documents not opened from a file, or whose source file was removed, return NO.
 *
 * C++: pso::pdf::Document::CanSaveIncrementally() (pso/pdf/document.h:592).
 */
@property (nonatomic, readonly) BOOL canSaveIncrementally;

/**
 * Clears the values of all password text fields (text fields with the Password flag).
 *
 * @discussion Saving writes password field values to the file like any other field value. Call this before saving
 * when the value should not be stored: it removes the value and blanks the masked appearance. The default value
 * of the field is kept. The text widgets of the affected pages are reloaded, so annotation objects obtained from
 * those pages earlier are replaced (CPDFPageDidLoadAnnotationNotification is posted for the new ones).
 * An incremental update only appends to the file, so a value stored by an earlier revision stays in the file;
 * save with a full rewrite to remove it (see canSaveIncrementally).
 *
 * C++: pso::pdf::Document::ClearPasswordFieldValues() (pso/pdf/document.h:194).
 * @return The number of fields that were cleared; 0 when no password field held a value.
 */
- (NSInteger)clearPasswordFieldValues;

/**
 * Compresses the document and writes the result to an output stream.
 *
 * @discussion The stream must already be open; the SDK writes to it but does not open, close or flush it, so the
 * caller owns it. Runs synchronously; completionHandler is called before the method returns. Requires the
 * compress-file license permission; without it nothing is written and completionHandler is called with NO.
 *
 * Unlike -writeOptimizeToURL:withOptimizeOptions:progressHandler:cancelHandler:completionHandler:, which optimizes
 * the document itself before writing it, this method optimizes a private copy that includes unsaved changes: the
 * document is left unchanged. The options are those of the URL method (CPDFOptimizeCOLImageOptionKey,
 * CPDFOptimizeFlagKey) and, like there, stay in effect for later calls. The trailer ID set with -setTrailerID2: is
 * not written; the output gets a new one.
 * If the run is cancelled or fails, part of the output may already have been written to the stream.
 *
 * C++: pso::pdf::Document::OptimizeSaveAsCopy(pso::core::FileWrite, bool) (pso/pdf/document.h:217).
 * @param outputStream An open output stream that receives the PDF bytes.
 * @param options See -writeOptimizeToURL:withOptimizeOptions:progressHandler:cancelHandler:completionHandler:.
 * @param isSaveFontSubset Whether to subset fonts before writing.
 * @param progressHandler Called with the index of the page being processed and the page count.
 * @param cancelHandler Polled during the run; return YES to cancel.
 * @param completionHandler Called with YES when the whole document was written.
 */
- (void)writeOptimizeToOutputStream:(NSOutputStream *)outputStream
                withOptimizeOptions:(NSDictionary *)options
                   isSaveFontSubset:(BOOL)isSaveFontSubset
                    progressHandler:(void (^_Nullable)(float cPageIndex, float totalPageIndex))progressHandler
                      cancelHandler:(BOOL (^_Nullable)(void))cancelHandler
                  completionHandler:(void (^_Nullable)(BOOL finished))completionHandler;

@end

NS_ASSUME_NONNULL_END

#endif

#import "CPDFDocument+Metadata.h"
#import "CPDFDocument+Catalog.h"
#import "CPDFDocument+Canvas.h"
