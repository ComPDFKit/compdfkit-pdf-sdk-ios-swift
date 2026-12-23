//
//  CPDFAViewController.swift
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

//-----------------------------------------------------------------------------------------
// The sample code illustrates how to convert PDF to the PDF standards using API,
// including PDF/A (1a, 1b, 2a, 2u, 2b, 3a, 3u, 3b), PDF/X (1a, 3, 4),
// PDF/E-1, PDF/UA-1 and PDF/VT (1, 2).
//-----------------------------------------------------------------------------------------

class CPDFAViewController: CSamplesBaseViewController {
    
    var isRun = false
    var commandLineStr = ""
    var convertedURLs: [URL] = []

    override func viewDidLoad() {
        super.viewDidLoad()

        // Do any additional setup after loading the view.
        self.explainLabel.text = NSLocalizedString("This sample shows how to convert PDF to PDF/A, PDF/X, PDF/E, PDF/UA and PDF/VT formats.", comment: "")
        
        self.commandLineTextView.text = ""
        isRun = false
        commandLineStr = ""

    }
    
    // MARK: - Action
    override func buttonItemClick_openFile(_ sender: Any) {
        if self.isRun && !self.convertedURLs.isEmpty {
            let alertController = UIAlertController(title: NSLocalizedString("Choose a file to open...", comment: ""), message: "", preferredStyle: .alert)
            
            if UIDevice.current.userInterfaceIdiom == .pad {
                alertController.popoverPresentationController?.sourceView = self.openfileButton
                alertController.popoverPresentationController?.sourceRect = self.openfileButton.bounds
            }
            
            for url in self.convertedURLs {
                let openAction = UIAlertAction(title: "   \(url.lastPathComponent)   ", style: .default) { _ in
                    self.openFile(with: url)
                }
                alertController.addAction(openAction)
            }
            
            let cancelAction = UIAlertAction(title: NSLocalizedString("Cancel", comment: ""), style: .cancel, handler: nil)
            
            alertController.addAction(cancelAction)
            
            present(alertController, animated: false, completion: nil)
        } else {
            let alertController = UIAlertController(title: NSLocalizedString("Choose a file to open...", comment: ""), message: "", preferredStyle: .alert)
            
            if UIDevice.current.userInterfaceIdiom == .pad {
                alertController.popoverPresentationController?.sourceView = self.openfileButton
                alertController.popoverPresentationController?.sourceRect = self.openfileButton.bounds
            }
            
            let noAction = UIAlertAction(title: NSLocalizedString("No files for this sample.", comment: ""), style: .default, handler: nil)
            
            let cancelAction = UIAlertAction(title: NSLocalizedString("Cancel", comment: ""), style: .cancel, handler: nil)
            
            alertController.addAction(noAction)
            alertController.addAction(cancelAction)
            
            present(alertController, animated: false, completion: nil)
        }

    }
    
    override func buttonItemClick_run(_ sender: Any) {
        if document != nil {
            self.isRun = true
            self.convertedURLs.removeAll()
            
            self.commandLineStr = "Running PDFA sample...\n\n"
            self.convertToPDFA(document)
            self.convertToPDFX(document)
            self.convertToPDFE(document)
            self.convertToPDFUA(document)
            self.convertToPDFVT(document)
            self.convertToInvoice(document)
            self.convert(document, to: .PDFA, typenum: 2, partType: .pdf_b, useICCData: true, fileName: "ConvertWithICCData")
            self.commandLineStr += "\nDone!\n"
            self.commandLineStr += "-------------------------------------\n"
            
            // Refresh commandline message
            self.commandLineTextView.text = self.commandLineStr
        } else {
            self.isRun = false
            self.commandLineStr += "The document is null, can't open..\n\n"
            self.commandLineTextView.text = self.commandLineStr
        }
    }
    
    // MARK: - Samples Methods

    func convertToPDFA(_ document: CPDFDocument?) {
        commandLineStr += "-------------------------------------\n"
        commandLineStr += "Samples 1: Convert PDF to PDF/A format\n"
        
        // PDF/A-1 supports the a and b parts, PDF/A-2 and PDF/A-3 support the a, u and b parts
        convert(document, to: .PDFA, typenum: 1, partType: .pdf_a, fileName: "ConvertToPDFA1aTest")
        convert(document, to: .PDFA, typenum: 1, partType: .pdf_b, fileName: "ConvertToPDFA1bTest")
        convert(document, to: .PDFA, typenum: 2, partType: .pdf_a, fileName: "ConvertToPDFA2aTest")
        convert(document, to: .PDFA, typenum: 2, partType: .pdf_u, fileName: "ConvertToPDFA2uTest")
        convert(document, to: .PDFA, typenum: 2, partType: .pdf_b, fileName: "ConvertToPDFA2bTest")
        convert(document, to: .PDFA, typenum: 3, partType: .pdf_a, fileName: "ConvertToPDFA3aTest")
        convert(document, to: .PDFA, typenum: 3, partType: .pdf_u, fileName: "ConvertToPDFA3uTest")
        convert(document, to: .PDFA, typenum: 3, partType: .pdf_b, fileName: "ConvertToPDFA3bTest")
    }
    
    func convertToPDFX(_ document: CPDFDocument?) {
        commandLineStr += "-------------------------------------\n"
        commandLineStr += "Samples 2: Convert PDF to PDF/X format\n"
        
        // PDF/X has no conformance part, the level is carried by typenum alone
        convert(document, to: .PDFX, typenum: 1, partType: .none, fileName: "ConvertToPDFX1aTest")
        convert(document, to: .PDFX, typenum: 3, partType: .none, fileName: "ConvertToPDFX3Test")
        convert(document, to: .PDFX, typenum: 4, partType: .none, fileName: "ConvertToPDFX4Test")
    }
    
    func convertToPDFE(_ document: CPDFDocument?) {
        commandLineStr += "-------------------------------------\n"
        commandLineStr += "Samples 3: Convert PDF to PDF/E format\n"
        
        convert(document, to: .PDFE, typenum: 1, partType: .none, fileName: "ConvertToPDFE1Test")
    }
    
    func convertToPDFUA(_ document: CPDFDocument?) {
        commandLineStr += "-------------------------------------\n"
        commandLineStr += "Samples 4: Convert PDF to PDF/UA format\n"
        
        // PDF/UA requires a document title and natural language
        let uaConfig = CPDFUAConfig()
        uaConfig.title = "ComPDFKit PDF/UA Sample"
        uaConfig.lauguage = .EN_US
        
        convert(document, to: .PDFUA, typenum: 1, partType: .none, uaConfig: uaConfig, fileName: "ConvertToPDFUA1Test")
    }
    
    func convertToPDFVT(_ document: CPDFDocument?) {
        commandLineStr += "-------------------------------------\n"
        commandLineStr += "Samples 5: Convert PDF to PDF/VT format\n"
        
        convert(document, to: .PDFVT, typenum: 1, partType: .none, fileName: "ConvertToPDFVT1Test")
        convert(document, to: .PDFVT, typenum: 2, partType: .none, fileName: "ConvertToPDFVT2Test")
    }
    
    func convert(_ document: CPDFDocument?, to format: CPDFStandardFormat, typenum: Int, partType: CPDFPartType, uaConfig: CPDFUAConfig? = nil, invoice: CPDFZUGFeRDConfig? = nil, useICCData: Bool = false, fileName: String) {
        guard let document = document else { return }
        // Get Sandbox path for saving the PDF File
        let path = NSHomeDirectory().appending("/Documents")
        let writeDirectoryPath = path.appending("/PDFA")
        
        if !FileManager.default.fileExists(atPath: writeDirectoryPath) {
            try? FileManager.default.createDirectory(atPath: writeDirectoryPath, withIntermediateDirectories: true, attributes: nil)
        }
        
        let writeFilePath = writeDirectoryPath.appending("/\(fileName).pdf")
        
        // Describe the target standard, e.g. PDF/A-2b is (PDFA, 2, b)
        let standardMode = CPDFStandardMode()
        standardMode.format = format
        standardMode.typenum = typenum
        standardMode.partType = partType
        
        // Save as the target standard. Passing nil for iccFilePath uses the built-in profile
        // (sRGB2014 for PDF/A, CoatedFOGRA39 for PDF/X).
        do {
            if useICCData {
                // nil uses the bundled ICC profile; callers can pass their own ICC Data here.
                try document.writeStandardPDF(toFilePath: writeFilePath, withType: standardMode, iccData: nil, with: uaConfig, isSaveFontSubset: false)
            } else {
                try document.writeStandardPDF(toFilePath: writeFilePath, withType: standardMode, iccFilePath: nil, with: uaConfig, zugferdConfig: invoice, isSaveFontSubset: false)
            }
            for warning in document.standardConversionWarnings {
                commandLineStr += "Warning \(warning.type.rawValue), page \(warning.pageIndex), count \(warning.count): \(warning.message)\n"
            }
            convertedURLs.append(URL(fileURLWithPath: writeFilePath))
            commandLineStr += "Done. Results saved in \(fileName).pdf\n"
        } catch let error as NSError {
            commandLineStr += "Failed to convert \(fileName).pdf (error code \(error.code)) \(error.localizedFailureReason ?? "")\n"
        }
    }

    func convertToInvoice(_ document: CPDFDocument?) {
        // The SDK embeds caller-supplied CII invoice XML unchanged. This small sample
        // demonstrates the API; production invoices require complete business data.
        let xml = """
        <?xml version="1.0" encoding="UTF-8"?>
        <rsm:CrossIndustryInvoice xmlns:rsm="urn:un:unece:uncefact:data:standard:CrossIndustryInvoice:100" xmlns:ram="urn:un:unece:uncefact:data:standard:ReusableAggregateBusinessInformationEntity:100">
          <rsm:ExchangedDocumentContext><ram:GuidelineSpecifiedDocumentContextParameter><ram:ID>urn:factur-x.eu:1p0:minimum</ram:ID></ram:GuidelineSpecifiedDocumentContextParameter></rsm:ExchangedDocumentContext>
          <rsm:ExchangedDocument><ram:ID>SAMPLE-001</ram:ID><ram:TypeCode>380</ram:TypeCode></rsm:ExchangedDocument>
          <rsm:SupplyChainTradeTransaction/>
        </rsm:CrossIndustryInvoice>
        """
        let config = CPDFZUGFeRDConfig(invoiceXMLData: Data(xml.utf8))
        commandLineStr += "\nFactur-X API example (illustrative invoice XML).\n"
        convert(document, to: .zugFeRD, typenum: 0, partType: .none, invoice: config, fileName: "ConvertToFacturXTest")
    }

    func openFile(with url: URL) {
        let activityVC = UIActivityViewController(activityItems: [url], applicationActivities: nil)
        activityVC.definesPresentationContext = true
        if UIDevice.current.userInterfaceIdiom == .pad {
            activityVC.popoverPresentationController?.sourceView = openfileButton
            activityVC.popoverPresentationController?.sourceRect = openfileButton.bounds
        }
        
        present(activityVC, animated: true, completion: nil)
        
        activityVC.completionWithItemsHandler = { activityType, completed, returnedItems, activityError in
            if completed {
                print("Success!")
            } else {
                print("Failed Or Canceled!")
            }
        }
    }

}
