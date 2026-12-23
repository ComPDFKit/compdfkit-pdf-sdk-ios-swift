//
//  AppDelegate.swift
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

@main
class AppDelegate: UIResponder, UIApplicationDelegate {

    var window: UIWindow?

    static let shared = AppDelegate()

    func application(_ application: UIApplication, didFinishLaunchingWithOptions launchOptions: [UIApplication.LaunchOptionsKey: Any]?) -> Bool {
        // Override point for customization after application launch.
        
        guard let xmlFliePath = Bundle.main.path(forResource: "license_key_ios", ofType: "xml") else {
            return true
        }
        
        verifyLicenseFormXML(xmlFliePath)
        
        if #available(iOS 13.0, *) {
            
        } else {
            let window = UIWindow.init(frame: UIScreen.main.bounds);
            self.configWindow(window: window)
        }
        
        return true
    }
    
    func verifyLicenseFormXML(_ xmlFliePath: String) {
        do {
            let error: NSError = NSError()
            let xmlData = try Data(contentsOf: URL(fileURLWithPath: xmlFliePath))
            let result = XMLReader.dictionary(forXMLData: xmlData, error: error)
            
            if let license = result?["license"] as? NSDictionary {
                
                if let typeDic = license["type"] as? NSDictionary {
                    
                    if let type = typeDic["text"] as? String, type == "online" {
                        CPDFKit.verify(withPath: xmlFliePath) { code, message in
                            print("Code: \(code), Message:\(String(describing: message))")
                        }
                    } else if let type = typeDic["text"] as? String, type == "offline" {
                        readLicenseDic(license, isOnline: false)
                    }
                    
                } else {
                    readLicenseDic(license, isOnline: false)
                }
                
            } else {
                print("License key can not be empty.")
            }
        } catch {
            
        }
    }
    
    func readLicenseDic(_ license: NSDictionary, isOnline: Bool) {
        if let keysDic = license["key"] as? NSDictionary {
            if let key = keysDic["text"] as? String {
                CPDFKit.verify(withKey: key)
            } else {
                print("License key can not be empty.")
            }
        } else {
            print("License key can not be empty.")
        }
    }
    
    
    func configWindow(window: UIWindow?) -> Void {
        self.window = window
        self.window?.backgroundColor = UIColor.white
        
        let filePathTest1 = Bundle.main.path(forResource: "CommonFivePage", ofType: "pdf")
        let filePathTest2 = Bundle.main.path(forResource: "PDF32000_2008", ofType: "pdf")
        let filePathTest3 = Bundle.main.path(forResource: "text", ofType: "pdf")
        let filePathTest4 = Bundle.main.path(forResource: "CreateAnnotationTest", ofType: "pdf")

        let documentFolder = NSHomeDirectory().appending("/Documents/Samples")

        if !FileManager.default.fileExists(atPath: documentFolder) {
            try? FileManager.default.createDirectory(atPath: documentFolder, withIntermediateDirectories: true, attributes: nil)
        }

        // Refresh the working copies on every launch. Keeping a copy from an earlier install would
        // leave samples running on an outdated file after the bundled test documents change.
        let documentURL1 = copyBundledFile(filePathTest1, to: documentFolder)
        let documentURL2 = copyBundledFile(filePathTest2, to: documentFolder)
        let documentURL3 = copyBundledFile(filePathTest3, to: documentFolder)
        let documentURL4 = copyBundledFile(filePathTest4, to: documentFolder)

        let viewVC = CSamplesFuctionViewController(filePaths: [documentURL1.path,documentURL2.path,documentURL3.path,documentURL4.path], password: nil)
        let navController = UINavigationController(rootViewController: viewVC)

        self.window!.rootViewController = navController
        self.window!.makeKeyAndVisible()
    }
    
    

    /// Copies a bundled file into `folder`, replacing any copy left by a previous launch or install.
    func copyBundledFile(_ sourcePath: String?, to folder: String) -> URL {
        let destinationURL = URL(fileURLWithPath: folder).appendingPathComponent((sourcePath as NSString?)?.lastPathComponent ?? "")
        guard let sourcePath = sourcePath else {
            return destinationURL
        }
        if FileManager.default.fileExists(atPath: destinationURL.path) {
            try? FileManager.default.removeItem(at: destinationURL)
        }
        try? FileManager.default.copyItem(at: URL(fileURLWithPath: sourcePath), to: destinationURL)
        return destinationURL
    }

    // MARK: UISceneSession Lifecycle
    @available(iOS 13.0, *)
    @MainActor func application(_ application: UIApplication, configurationForConnecting connectingSceneSession: UISceneSession, options: UIScene.ConnectionOptions) -> UISceneConfiguration {
        // Called when a new scene session is being created.
        // Use this method to select a configuration to create the new scene with.
        return UISceneConfiguration(name: "Default Configuration", sessionRole: connectingSceneSession.role)
    }

    @available(iOS 13.0, *)
    @MainActor func application(_ application: UIApplication, didDiscardSceneSessions sceneSessions: Set<UISceneSession>) {
        // Called when the user discards a scene session.
        // If any sessions were discarded while the application was not running, this will be called shortly after application:didFinishLaunchingWithOptions.
        // Use this method to release any resources that were specific to the discarded scenes, as they will not return.
    }


}

