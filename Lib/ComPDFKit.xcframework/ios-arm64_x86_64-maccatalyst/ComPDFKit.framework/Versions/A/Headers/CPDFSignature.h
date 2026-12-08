//
//  CPDFSignature.h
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

@class CPDFDocument;
@class CPDFSignatureWidgetAnnotation;

typedef NS_ENUM(NSInteger, CPDFSignatureOCSPStatus) {
    CPDFSignatureOCSPStatusNone = -2,
    CPDFSignatureOCSPStatusFail = -1,
    CPDFSignatureOCSPStatusGood = 0,
    CPDFSignatureOCSPStatusRevoked = 1
};

/**
 * The source of the time associated with a PDF signature.
 */
typedef NS_ENUM(NSInteger, CPDFSignatureTimestampSource) {
    /** The signature has no timestamp information. */
    CPDFSignatureTimestampSourceNone = 0,
    /** The signing time comes from the signer's local clock. */
    CPDFSignatureTimestampSourceLocalClock,
    /** The signature contains an embedded RFC 3161 timestamp token. */
    CPDFSignatureTimestampSourceEmbedded,
    /** The signature is a document timestamp. */
    CPDFSignatureTimestampSourceDocument,
};

typedef NS_ENUM(NSInteger, CPDFSignatureAlgorithmType) {
    CPDFSignatureAlgorithmTypeRSA_RSA = 0, /*RSA_RSA*/
    CPDFSignatureAlgorithmTypeMD2RSA, /*MD2RSA*/
    CPDFSignatureAlgorithmTypeMD4RSA, /*MD4RSA*/
    CPDFSignatureAlgorithmTypeMD5RSA, /*MD5RSA*/
    CPDFSignatureAlgorithmTypeSHA1RSA, /*SHA1RSA*/
    CPDFSignatureAlgorithmTypeSHA256RSA, /*SHA256RSA*/
    CPDFSignatureAlgorithmTypeSM3SM2, /*SM3SM2*/
};

typedef NS_OPTIONS(NSInteger, CPDFSignatureKeyUsageType) {
    CPDFSignatureKeyUsageTypeEncipherOnly = (1),            /*Encipher Only*/
    CPDFSignatureKeyUsageTypeCRLSignature = (1UL << 1),            /*CRL Signature*/
    CPDFSignatureKeyUsageTypeCertificateSignature = (1UL << 2),    /*Certificate Signature*/
    CPDFSignatureKeyUsageTypeKeyAgreement= (1UL << 3),             /*Key Agreement*/
    CPDFSignatureKeyUsageTypeDataEncipherment = (1UL << 4),        /*Data Encipherment*/
    CPDFSignatureKeyUsageTypeKeyEncipherment = (1UL << 5),         /*Key Encipherment*/
    CPDFSignatureKeyUsageTypeNonRepudiation = (1UL << 6),          /*Non-Repudiation*/
    CPDFSignatureKeyUsageTypeDigitalSignature = (1UL << 7),        /*Digital Signature*/
    CPDFSignatureKeyUsageTypeDDecipherOnly = (1UL << 15),           /*Decipher Only*/
};

/**
 * Extended key usage (EKU) purposes of a certificate. Values match the core library's bit flags.
 *
 * @note Only the six purposes below are reported. Document-signing EKUs such as
 * Adobe's 1.2.840.113583.1.1.5 or Microsoft's 1.3.6.1.4.1.311.10.3.12 are not decoded by the core library.
 */
typedef NS_OPTIONS(NSInteger, CPDFSignatureExtendedKeyUsage) {
    CPDFSignatureExtendedKeyUsageNone = 0,
    CPDFSignatureExtendedKeyUsageServerAuth = (1UL << 0),       /*id-kp-serverAuth*/
    CPDFSignatureExtendedKeyUsageClientAuth = (1UL << 1),       /*id-kp-clientAuth*/
    CPDFSignatureExtendedKeyUsageCodeSigning = (1UL << 2),      /*id-kp-codeSigning*/
    CPDFSignatureExtendedKeyUsageEmailProtection = (1UL << 3),  /*id-kp-emailProtection*/
    CPDFSignatureExtendedKeyUsageTimeStamping = (1UL << 4),     /*id-kp-timeStamping*/
    CPDFSignatureExtendedKeyUsageOCSPSigning = (1UL << 5),      /*id-kp-OCSPSigning*/
};

/**
 * The public key algorithm of a certificate.
 */
typedef NS_ENUM(NSInteger, CPDFSignatureKeyType) {
    /** The core library could not determine the key type. */
    CPDFSignatureKeyTypeUnknown = -1,
    CPDFSignatureKeyTypeRSA = 0,
    CPDFSignatureKeyTypeECC = 1,
    CPDFSignatureKeyTypeDSA = 2,
    CPDFSignatureKeyTypeDH = 3,
};

/**
 * Where trust in a signer certificate comes from.
 */
typedef NS_ENUM(NSInteger, CPDFSignatureTrustSource) {
    /** Not found in the loaded AATL / EUTL lists, nor in the local trusted-certificate folder. */
    CPDFSignatureTrustSourceUntrusted = 0,
    /** The certificate is on the Adobe Approved Trust List loaded with +[CPDFSignature loadAATLAndEUTLWithAATLPath:EUTLPath:cachePath:]. */
    CPDFSignatureTrustSourceAATL,
    /** The certificate is on the EU Trusted List loaded with the same call. */
    CPDFSignatureTrustSourceEUTL,
    /** The certificate is in, or chains to, the local trusted-certificate folder (-[CPDFSignatureCertificate addToTrustedCertificates]). */
    CPDFSignatureTrustSourceManuallyTrusted,
};

/**
 * The outcome of checking a PKCS#12 password.
 */
typedef NS_ENUM(NSInteger, CPDFPKCS12PasswordCheckResult) {
    /** The password opens the PKCS#12 bundle. */
    CPDFPKCS12PasswordCheckResultCorrect = 0,
    /** The data is a PKCS#12 bundle, but the password does not open it. */
    CPDFPKCS12PasswordCheckResultIncorrectPassword,
    /** The data is not a PKCS#12 bundle at all. */
    CPDFPKCS12PasswordCheckResultNotPKCS12,
    /** The file does not exist, cannot be read, or is empty. */
    CPDFPKCS12PasswordCheckResultUnreadable,
};

typedef NS_ENUM(NSInteger, CPDFModifyType) {
    CPDFModifyNone = 0,
    CPDFModifyAddPage,
    CPDFModifyDeletePage,
    CPDFModifyPage,
    CPDFModifyAddAnnotation,
    CPDFModifyDeleteAnnotation,
    CPDFModifyAnnotation,
    CPDFModifyFillForm,
    CPDFModifyRootIncrease,
    CPDFModifyDocument
};

typedef NS_ENUM(NSInteger, CPDFCertUsage) {
    CPDFCertUsageDigSig = 1,
    CPDFCertUsageDataEnc = 2,
    CPDFCertUsageAll = 3,
};

@interface CPDFModifyInfo : NSObject

/**
 * Modify types.
 */
@property (nonatomic,readonly) CPDFModifyType type;

/**
 * Change the page number of the document.
 */
@property (nonatomic,readonly) NSInteger pageIndex;

/**
 * Annotation types. When the annotation type is CPDFModifyAddAnnotation, CPDFModifyDeleteAnnotation, or CPDFModifyAnnotation, there would be a value.
 */
@property (nonatomic,readonly) NSInteger annotationType;

/**
 * Form field types. When the form field type is CPDFModifyFillForm, there would be a value.
 */
@property (nonatomic,readonly) NSInteger formType;

/**
 * The differences after modifying.
 */
@property (nonatomic,readonly) NSString *info;

@end

@interface CPDFSignatureCertificate : NSObject

/**
 * Certificate version.
 */
@property (nonatomic,readonly) NSString *version;

/**
 * Get the signature algorithm.
 */
@property (nonatomic,readonly) NSString *signatureAlgorithmOID;

/**
 * Get the type of signature algorithm.
 */
@property (nonatomic,readonly) CPDFSignatureAlgorithmType signatureAlgorithmType;

/**
 * Get the subject of the certificate.
 */
@property (nonatomic,readonly) NSString *subject;

/**
 * C (Country), ST (Province), L (Locality)；O (Organization), OU (Organizational Unit), CN (Common Name)
 */
@property (nonatomic,readonly) NSDictionary *subjectDict;

/**
 * Get the issuer of the certificate.
 */
@property (nonatomic,readonly) NSString *issuer;

/**
 * C (Country), ST (Province), L (Locality)；O (Organization), OU (Organizational Unit), CN (Common Name)
 */
@property (nonatomic,readonly) NSDictionary *issuerDict;

/**
 * Get the serial number of the certificate.
 */
@property (nonatomic,readonly) NSString *serialNumber;

/**
 * Get the validity start date.
 */
@property (nonatomic,readonly) NSDate *validityStarts;

/**
 * Get the validity end date.
 */
@property (nonatomic,readonly) NSDate *validityEnds;

@property (nonatomic,readonly) NSString *date;

/**
 * Get the access of the issuer information.
 */
@property (nonatomic,readonly) NSArray<NSDictionary *> *authorityInfoAccess;

/**
 * Get the subject's key identifier.
 */
@property (nonatomic,readonly) NSString *subjectKeyIdentifier;

/**
 * Get the types of key usage.
 */
@property (nonatomic,readonly) CPDFSignatureKeyUsageType keyUsage;

/**
 * Get the certificate policies.
 */
@property (nonatomic,readonly) NSString *certificatePolicies;

/**
 * Get the issuer‘s key identifier.
 */
@property (nonatomic,readonly) NSString *authorityKeyIdentifier;

/**
 * Get the CRL Distribution Points.
 */
@property (nonatomic,readonly) NSArray<NSString *> *CRLDistributionPoints;

/**
 * Basic Constraints.
 */
@property (nonatomic,readonly) NSString *basicConstraints;

/**
 * Public Key.
 */
@property (nonatomic,readonly) NSString *publicKey;

/**
 * Get X.509 data.
 */
@property (nonatomic,readonly) NSString *X509Data;

/**
 * SHA1 digest.
 */
@property (nonatomic,readonly) NSString *SHA1Digest;

/**
 * MD5 digest.
 */
@property (nonatomic,readonly) NSString *MD5Digest;

/**
 * SHA-256 fingerprint, computed by the SDK over the DER encoding of the certificate.
 *
 * Formatted like SHA1Digest (same letter case and separators), so the two can be shown side by side.
 * Nil when the certificate cannot be encoded.
 */
@property (nonatomic,readonly) NSString *SHA256Digest;

/**
 * Extended key usage (EKU) purposes. CPDFSignatureExtendedKeyUsageNone when the certificate has no EKU extension.
 */
@property (nonatomic,readonly) CPDFSignatureExtendedKeyUsage extendedKeyUsage;

/**
 * The public key algorithm.
 */
@property (nonatomic,readonly) CPDFSignatureKeyType keyType;

/**
 * Whether this certificate is on the loaded Adobe AATL or EU EUTL trust list.
 *
 * Returns CPDFSignatureTrustSourceAATL, CPDFSignatureTrustSourceEUTL, or CPDFSignatureTrustSourceUntrusted;
 * the local trusted-certificate folder is not consulted here — see -[CPDFSigner trustSource].
 *
 * @note Reports Untrusted until +[CPDFSignature loadAATLAndEUTLWithAATLPath:EUTLPath:cachePath:] or
 * +[CPDFSignature loadAATLAndEUTLFromCachePath:] has loaded the lists in this process.
 */
@property (nonatomic,readonly) CPDFSignatureTrustSource trustListSource;

/**
 * OCSP url.
 */
@property (nonatomic,readonly) NSString *ocspURL;

/**
 * OCSP authentication status.
 */
@property (nonatomic,readonly) CPDFSignatureOCSPStatus ocspStatus;

/**
 * Be trusted or not.
 */
@property (nonatomic,readonly) BOOL isTrusted;

/**
 * OCSP authentication.
 */
- (void)verifyOCSPWithCompletionHandler:(void (^)(BOOL result, CPDFSignatureOCSPStatus ocspStatus))handler;

/**
 * Export the certificate to a file.
 * @param path Certificate save path.
 * @return Return true: Export successfully. Return false: Export failed.
 */
- (BOOL)exportToFilePath:(NSString *)filePath;

/**
 * The DER-encoded bytes of this certificate, or nil when the certificate is
 * unavailable or cannot be encoded.
 *
 * This is the raw form that chain building and revocation lookup take as input;
 * the digest and X509Data properties above are text renderings and are not
 * interchangeable with it.
 *
 * Failure is reported as nil rather than as an empty NSData.
 */
- (NSData *)DERData;

/**
 * Set up a certificate trust folder, default sandbox path.
 */
+ (void)setSignCertTrustedFolder:(NSString *)signCertTrustedFolder
                      fileFolder:(NSString *)fileFolder;

/**
 * Remove a certificate trust folder, default sandbox path.
 */
+ (void)removeSignCertTrustedFolder:(NSString *)signCertTrustedFolder
                         fileFolder:(NSString *)fileFolder;

/**
 * Add certificate to the trusted list.
 */
- (BOOL)addToTrustedCertificates;

/**
     * Check whether the password of the certificate file is correct.
     * @param path The certificate file path.
     * @param password The password of the certificate file.

     * @return If the return value is not null, the password is correct.
*/
+ (CPDFSignatureCertificate *)certificateWithPKCS12Path:(NSString *)path password:(NSString *)password;

/**
 * Read the certificate of an in-memory PKCS#12 bundle, for example one exported from the keychain.
 * @param data The PKCS#12 bytes.
 * @param password The bundle password, or nil when it has none.
 * @return The certificate, or nil when the data cannot be opened with the password.
 */
+ (CPDFSignatureCertificate *)certificateWithPKCS12Data:(NSData *)data password:(NSString *)password;

/**
 * Check a PKCS#12 password and tell a wrong password apart from other failures.
 *
 * Use this to keep a password prompt open on a wrong password instead of failing the signing call.
 * @param path The PKCS#12 file path.
 * @param password The password to check, or nil for none.
 *
 * @note CPDFPKCS12PasswordCheckResultNotPKCS12 is decided from the outer structure of the file.
 * A bundle that is damaged inside an intact outer structure reports IncorrectPassword.
 */
+ (CPDFPKCS12PasswordCheckResult)checkPKCS12AtPath:(NSString *)path password:(NSString *)password;

/**
 * As +checkPKCS12AtPath:password:, for an in-memory PKCS#12 bundle.
 */
+ (CPDFPKCS12PasswordCheckResult)checkPKCS12Data:(NSData *)data password:(NSString *)password;

/**
 * The certificate is trusted or not.
 */
- (void)checkCertificateIsTrusted;

@end

@class CPDFSignature;

@interface CPDFSigner : NSObject

/**
 * Whether authorized by the signer.
 */
@property (nonatomic,readonly) BOOL isSignVerified;

/**
 * Whether the certificate is in the trusted list.
 */
@property (nonatomic,readonly) BOOL isCertTrusted;

/**
 * Get the certificate.
 */
@property (nonatomic,readonly) NSArray<CPDFSignatureCertificate*> *certificates;

/**
 * Get the timestamp signature.
 */
@property (nonatomic,readonly) CPDFSignature *timestampSignature;

/**
 * Get the time on the timestamps signature.
 */
@property (nonatomic,readonly) NSDate *authenDate;

/**
 * Where trust in this signer's certificate comes from: the loaded AATL / EUTL lists first,
 * then the local trusted-certificate folder.
 *
 * The folder part is the same result isCertTrusted reports, so call -[CPDFSignature verifySignatureWithDocument:]
 * (or read -[CPDFSignature signers], which runs the folder check) before reading this.
 * A certificate on both lists reports the list the core library matches first.
 *
 * @note AATL / EUTL membership is a fingerprint lookup; it does not by itself verify the signature or the chain.
 */
@property (nonatomic,readonly) CPDFSignatureTrustSource trustSource;

#if TARGET_OS_IPHONE
/**
 * The AATL / EUTL status the core library reports for the signature this signer belongs to.
 *
 * Returns CPDFSignatureTrustSourceAATL, CPDFSignatureTrustSourceEUTL, or CPDFSignatureTrustSourceUntrusted; captured
 * when the signature loads its signers. Unlike trustSource, neither the certificates' own trust list lookup nor the
 * local trusted-certificate folder is consulted.
 *
 * @note Reports Untrusted until +[CPDFSignature loadAATLAndEUTLWithAATLPath:EUTLPath:cachePath:] or
 * +[CPDFSignature loadAATLAndEUTLFromCachePath:] has loaded the lists in this process.
 */
@property (nonatomic,readonly) CPDFSignatureTrustSource signatureTrustListSource;
#endif

@end

@interface CPDFSignature : NSObject
/**
 * Get signer of who signed the document.
 */
@property (nonatomic,readonly) NSArray<CPDFSigner *> *signers;

/**
 * Get all changes to the document.
 */
@property (nonatomic,readonly) NSArray<CPDFModifyInfo *> *modifyInfos;

/**
 * Get the field name of signature form field.
 */
@property (nonatomic,readonly) NSString *fieldName;

/**
 * Get the location where the signature form field is located.
 */
@property (nonatomic,readonly) CGRect bounds;

/**
 * The name of the signer or issuer who signed the document.
 */
@property (nonatomic,readonly) NSString *name;

/**
 * Get the signing time of the document.
 */
@property (nonatomic,readonly) NSDate *date;

/**
 * Get the filter of the signature.
 */
@property (nonatomic,readonly) NSString *filter;

/**
 * Get the sub filter of the signature.
 */
@property (nonatomic,readonly) NSString *subFilter;

/**
 * The source of the time associated with this signature.
 */
@property (nonatomic,readonly) CPDFSignatureTimestampSource timestampSource;

/**
 * Whether this signature contains an embedded RFC 3161 timestamp token.
 */
@property (nonatomic,readonly) BOOL hasEmbeddedTimestamp;

/**
 * Get the signing reason.
 */
@property (nonatomic,readonly) NSString *reason;

/**
 * The hostname or physical location of the CPU which was used to sign the document.
 */
@property (nonatomic,readonly) NSString *location;

/**
 Signature Permission
  * The access permissions granted for this document.
  *
  * @discussion Valid values shall be:
  *     1: No changes to the document shall be permitted. Any change to the document shall invalidate the signature.
  *     2: Permitted changes shall be filling in forms, instantiating page templates, and signing. Other changes shall invalidate the signature.
  *     3: Permitted changes shall be filling in forms, instantiating page templates, signing, and annotation creation, deletion, and modification. Other changes shall invalidate the signature.
*/
@property (nonatomic,readonly) NSInteger permissions;

/**
 * Get the page index of the signature.
 * @param document CPDFDocument object.
 * @return Return the page index of the signature, or NSNotFound if the signature widget is not on any page.
*/
- (NSUInteger)pageIndexWithDocument:(CPDFDocument *)document;

/**
 * Verify the permissions.
 * @param document The CPDFDocument object that needs to be verified.
*/
- (void)verifySignatureWithDocument:(CPDFDocument *)document;

/**
    * Verify the signature.
    * You need to sign the document properly first before verifying it.
*/
- (BOOL)verifySignature:(CPDFDocument *)document;

/**
    * Verify the document.
    * You need to sign the document properly first before verifying it.
*/
- (BOOL)verifyDocument:(CPDFDocument *)document;

/**
 * Verify the timestamp.
 * @return Return true: Trusted timestamp server. Return false: Local system time (untrusted).
*/
- (BOOL)verifyTimestampAuthority;

/**
 * Sign the corresponding signature field.
 * @param document Signed file object CPDFDocument.
 * @return Sign forms.
*/
- (CPDFSignatureWidgetAnnotation *)signatureWidgetAnnotationWithDocument:(CPDFDocument *)document;

/**
 * Create a PKCS12 certificate.
 * C (Country), ST (Province), L (Locality)；O (Organization), OU (Organizational Unit), CN (Common Name), emailAddress (Email Address).
 * info: "/C=cn/ST=bj/L=bj/O=hd/OU=dev/CN=hello/emailAddress=hello@world.com"
 * @param info  object.
 * @param password  Certificate file password.
 * @param save_path Certificate file save path.
 * @param certUsage The usage of this certificate.
 * @return Return true: Succeed. Return false: Fail.
*/
+ (BOOL)generatePKCS12CertWithInfo:(NSDictionary *)info password:(NSString *)password toPath:(NSString *)path certUsage:(CPDFCertUsage)certUsage;

/**
 * Create a self-signed PKCS#12 certificate in memory, without writing a file.
 * @param info Subject fields, as for +generatePKCS12CertWithInfo:password:toPath:certUsage:.
 * @param password Certificate file password.
 * @param certUsage The usage of this certificate.
 * @return The PKCS#12 bytes, or nil on failure.
 */
+ (NSData *)generatePKCS12CertDataWithInfo:(NSDictionary *)info password:(NSString *)password certUsage:(CPDFCertUsage)certUsage;

/**
 * Parse the Adobe AATL and EU EUTL trust lists and write the extracted trust
 * certificate SHA1 lists to a cache, so later launches can use
 * +loadAATLAndEUTLFromCachePath: instead of parsing the lists again.
 *
 * Call this once per trust-list update; it is the only thing that populates the
 * cache that +loadAATLAndEUTLFromCachePath: reads.
 *
 * @param AATLPath  Path of the AATL file.
 * @param EUTLPath  Path of the EUTL file.
 * @param cachePath Cache path prefix to write. Must be writable.
 * @return Return true: Succeed. Return false: Fail.
 */
+ (BOOL)loadAATLAndEUTLWithAATLPath:(NSString *)AATLPath EUTLPath:(NSString *)EUTLPath cachePath:(NSString *)cachePath;

/**
 * Load the AATL / EUTL trust certificate SHA1 lists from a cache previously
 * written by +loadAATLAndEUTLWithAATLPath:EUTLPath:cachePath:, skipping the
 * parse of the original trust-list files.
 *
 * @param cachePath The same cache path prefix that was passed when the cache was
 *                  written. Fails if nothing has ever written that cache.
 * @return Return true: Succeed. Return false: Fail.
 */
+ (BOOL)loadAATLAndEUTLFromCachePath:(NSString *)cachePath;

/**
 * Queries the currently loaded AATL/EUTL lists without creating a certificate object.
 * Accepts a SHA-1 digest as 40 case-insensitive hexadecimal digits or 20 colon-separated
 * hexadecimal byte pairs, with optional surrounding whitespace. Returns Untrusted for
 * invalid input, absent lists, or no match. List membership does not validate the certificate,
 * its chain, or a signature and does not include manually trusted certificates.
 */
+ (CPDFSignatureTrustSource)trustListSourceForSHA1Fingerprint:(NSString *)fingerprint;

@end
