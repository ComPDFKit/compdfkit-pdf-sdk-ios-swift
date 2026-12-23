//
//  CStandardValidationViewController.swift
//  Samples
//
//  Copyright © 2014-2024 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

import UIKit
import ComPDFKit

// Uses the same sample layout as conversion, with an independent validation journey.
class CStandardValidationViewController: CSamplesBaseViewController {
    override func viewDidLoad() {
        super.viewDidLoad()
        title = "PDF Standard Validation"
        explainLabel.text = "Basic standard checks, not full certification. PDF/X, PDF/UA and PDF/VT checks are experimental."
        openfileButton.isHidden = true
        commandLineTextView.text = ""
    }

    override func buttonItemClick_run(_ sender: Any) {
        guard let document = document else {
            commandLineTextView.text = "No document loaded."
            return
        }
        var output = "Validating the source document.\n"
        let detected = document.standardType()
        output += "Declared format: \(detected.format.rawValue), level: \(detected.typenum), part: \(detected.partType.rawValue)\n"
        var targets: [(String, CPDFStandardFormat, Int, CPDFPartType)] = []
        for level in 1...3 {
            for (partName, part) in [("a", CPDFPartType.pdf_a), ("b", .pdf_b), ("u", .pdf_u)] where level != 1 || partName != "u" {
                targets.append(("PDF/A-\(level)\(partName)", .PDFA, level, part))
            }
        }
        targets += [("PDF/X-1a", .PDFX, 1, .none), ("PDF/X-3", .PDFX, 3, .none), ("PDF/X-4", .PDFX, 4, .none),
                    ("PDF/E-1", .PDFE, 1, .none), ("PDF/E-2", .PDFE, 2, .none), ("PDF/UA", .PDFUA, 1, .none),
                    ("PDF/VT", .PDFVT, 1, .none), ("ZUGFeRD / Factur-X", .zugFeRD, 0, .none)]
        for (name, format, level, part) in targets {
            let mode = CPDFStandardMode()
            mode.format = format
            mode.typenum = level
            mode.partType = part
            guard let result = document.validateStandardPDF(withType: mode, basePath: nil) else {
                output += "\n\(name): unavailable (check document, license and supported target).\n"
                continue
            }
            output += "\n\(name): \(result.passed ? "PASS" : "FAIL")\n"
            for issue in result.issues {
                output += describe(issue) + "\n"
            }
        }
        commandLineTextView.text = output + "\nDone."
    }

    // standardName and ruleId may be empty, so only non-empty parts are shown.
    private func describe(_ issue: CPDFStandardValidationIssue) -> String {
        let severity: String
        switch issue.severity {
        case .error: severity = "Error"
        case .warning: severity = "Warning"
        case .info: severity = "Info"
        @unknown default: severity = "Unknown"
        }
        let rule = [issue.standardName, issue.ruleId].filter { !$0.isEmpty }.joined(separator: " / ")
        var line = "[\(severity)]"
        if !rule.isEmpty {
            line += " \(rule)"
        }
        line += " (code \(issue.code)"
        line += issue.pageIndex >= 0 ? ", page index \(issue.pageIndex))" : ", document)"
        return line + ": \(issue.message)"
    }
}
