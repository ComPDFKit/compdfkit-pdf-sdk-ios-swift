//
//  CPDFDocument+Metadata.h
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

typedef NS_ENUM(NSInteger, CPDFTrappedState) {
    CPDFTrappedStateNotSet = 0,
    CPDFTrappedStateTrue,
    CPDFTrappedStateFalse,
    CPDFTrappedStateUnknown,
};

/// Opt-in updates to apply before saving. All updates are off by default.
@interface CPDFMetadataSaveOptions : NSObject
@property (nonatomic) BOOL updateModificationDate;
@property (nonatomic) BOOL setCreationDateIfMissing;
@property (nonatomic) BOOL syncXMP;
/// A nil or empty value leaves the existing Producer untouched.
@property (nonatomic, copy, nullable) NSString *producer;
@end

@interface CPDFDocument (Metadata)

/// Reads a document Info entry. Keys are case-sensitive PDF names without a leading slash.
/// Returns nil if the entry is absent, or an empty string if its text is empty.
- (nullable NSString *)infoTextForKey:(NSString *)key;
/// Sets a standard or custom Info entry. Values for CreationDate and ModDate must parse as dates and
/// Trapped accepts only True, False or Unknown; other keys, custom ones included, take any text.
- (BOOL)setInfoText:(NSString *)text forKey:(NSString *)key;
/// Removes an Info entry. Returns NO if the entry did not exist.
- (BOOL)removeInfoForKey:(NSString *)key;
/// Returns all Info keys, including custom keys, in no guaranteed order.
- (NSArray<NSString *> *)infoKeys;

/// Reads an Info entry as a PDF date. Typically CreationDate or ModDate, but any key whose value is a
/// PDF date string (for example a custom date entry) can be read. Dates without a UTC offset are
/// interpreted as UTC. Returns nil for missing entries, invalid keys or values that are not PDF dates.
- (nullable NSDate *)infoDateForKey:(NSString *)key;
/// Reads an Info date with the UTC offset it was stored with. The components carry the stored
/// wall-clock fields (year to second) in the Gregorian calendar. timeZone is a fixed-offset zone for
/// the stored offset ("Z" gives GMT), or nil when the value has no offset; in that case the calendar
/// treats the fields as UTC, as -infoDateForKey: does. components.date gives the same instant as
/// -infoDateForKey:. Returns nil in the same cases as -infoDateForKey:.
- (nullable NSDateComponents *)infoDateComponentsForKey:(NSString *)key;
/// Writes a PDF date in UTC ("Z") with one-second precision. Typically CreationDate or ModDate, but any
/// key is written (a custom key, or even a text key such as Title, then holds a date string).
- (BOOL)setInfoDate:(NSDate *)date forKey:(NSString *)key;
/// Writes a PDF date as the wall-clock time in `timeZone` together with its UTC offset at that instant
/// (for example D:20261015103000+08'00'), so the offset survives save and reopen and can be read back
/// with -infoDateComponentsForKey:. PDF offsets have minute precision: an offset with extra seconds
/// (historical local mean time) is truncated to whole minutes and the wall-clock time adjusted so the
/// instant is unchanged. A nil time zone writes UTC, the same as -setInfoDate:forKey:.
- (BOOL)setInfoDate:(NSDate *)date timeZone:(nullable NSTimeZone *)timeZone forKey:(NSString *)key;

- (CPDFTrappedState)trappedState;
/// Pass CPDFTrappedStateNotSet to remove the entry.
- (BOOL)setTrappedState:(CPDFTrappedState)state;

/// Returns the raw UTF-8 XMP packet, or nil if unavailable.
- (nullable NSString *)xmpMetadata;
/// Replaces the packet only if it is well-formed XML containing RDF.
- (BOOL)setXMPMetadata:(NSString *)xmpMetadata;
/// Removes the XMP packet. Returns NO if it did not exist.
- (BOOL)removeXMPMetadata;
/// Updates the mapped XMP properties from Info, creating a packet if needed. Unmapped properties
/// are preserved. If the existing packet cannot be parsed, it is left untouched and NO is returned.
- (BOOL)syncInfoToXMP;
/// Updates Info entries for mapped properties present in XMP. Other Info entries are unchanged.
- (BOOL)syncXMPToInfo;

/// Copies the options for subsequent saves of this document. Pass nil to turn all updates off.
/// Does not change the legacy in-memory modification date update after save.
- (void)setMetadataSaveOptions:(nullable CPDFMetadataSaveOptions *)options;
/// Returns a copy of the options currently applied to saves of this document (all off by default).
/// The producer is nil when no Producer override is set. Changing the returned object has no effect
/// until it is passed to -setMetadataSaveOptions:.
- (CPDFMetadataSaveOptions *)metadataSaveOptions;

@end

NS_ASSUME_NONNULL_END
