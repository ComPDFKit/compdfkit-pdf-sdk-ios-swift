//
//  CPDFViewController.swift
//  PDFViewer-Swift
//
//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.
//

import UIKit
import ComPDFKit
import AVFAudio
import AVFoundation
import MobileCoreServices

import UniformTypeIdentifiers

open class CPDFViewController: CPDFViewBaseController,CPDFFormBarDelegate,CPDFSoundPlayBarDelegate,CPDFAnnotationBarDelegate,CPDFToolsViewControllerDelegate,CPDFNoteOpenViewControllerDelegate,CPDFEditToolBarDelegate,CPDFSignatureViewControllerDelegate,CPDFKeyboardToolbarDelegate,CPDFDigitalSignatureToolBarDelegate,CImportCertificateViewControllerDelegate,CDigitalTypeSelectViewDelegate
,CPDFSigntureVerifyViewControllerDelegate,CSignatureTypeSelectViewDelegate,UINavigationControllerDelegate,UIImagePickerControllerDelegate, CreateCertificateInfoViewControllerDelegate,CPDFAddReplyViewControllerDelegate,CPDFViewReplyViewControllerDelegate {
    
    
    public var annotationBar: CPDFAnnotationToolBar?
    
    public var formBar: CPDFFormToolBar?
    
    var soundPlayBar: CPDFSoundPlayBar?
    
    var annotationManage: CAnnotationManage?
    
    public var toolBar: CPDFEditToolBar?
    
    var baseVC: CPDFEditViewController?
    
    var editMode: CPDFEditMode = .all
    
    var signatureAnnotation: CPDFSignatureWidgetAnnotation?
    
    var addImageRect: CGRect = CGRect.zero
    
    var addImagePage: CPDFPage?
        
    public var digitalSignatureBar: CPDFDigitalSignatureToolBar?
    
    lazy var signtureViewController: CPDFSigntureViewController = {
        return CPDFSigntureViewController.init()
    }()
    
    var signtureVerifyViewController: CPDFSigntureVerifyViewController?
    
    var pkcs12DocumentPickerViewController: UIDocumentPickerViewController?
    
    var isSelctSignature: Bool = false
    
    // MARK: - ViewController Methods
    
    public override func viewDidLoad() {
        super.viewDidLoad()
        
        if let configuration = self.configuration, configuration.navbarDisplayState == .never {
            self.navigationController?.setNavigationBarHidden(true, animated: false)
            self.navigationController?.toolbar.isHidden = true
            self.pdfListView?.isHideBottomBar = true
        }
        
        self.initAnnotationBar()
        self.initWithEditTool()
        self.initWithFormTool()
        self.initDigitalSignatureBar()
        
        let editConfig = pdfListView?.editingConfig
        if self.configuration?.eidtDefaultBorderDict["borderWidth"] == nil {
            editConfig?.editingBorderWidth = 1.0
        }
        if self.configuration?.allSelectedBorderDict["borderWidth"] == nil {
            editConfig?.editingSelectionBorderWidth = 1.0
        }
        
        if let availableViewModes = self.configuration?.availableViewModes, !availableViewModes.contains(self.configuration?.enterToolModel ?? .viewer), self.configuration?.enterToolModel != .pageEdit {
            self.configuration?.enterToolModel = .viewer
            if !availableViewModes.contains(.viewer) {
                self.configuration?.availableViewModes.append(.viewer)
            }
        }
        
        switch self.configuration?.enterToolModel {
        case .viewer:
            self.enterViewerMode()
        case .annotation:
            self.enterAnnotationMode()
        case .form:
            self.enterFormMode()
        case .edit:
            self.enterEditMode()
        case .pageEdit:
            self.enterViewerMode()
            self.enterPDFPageEdit()
            
        case .signature:
            enterSignatureMode()
        default:
            break
        }
        
        NotificationCenter.default.addObserver(self, selector: #selector(signatureHaveChangeDidChangeNotification(_:)), name: CSignatureHaveChangeDidChangeNotification, object: nil)
        
        NotificationCenter.default.addObserver(self, selector: #selector(signatureTrustCerDidChangeNotification(_:)), name: CSignatureTrustCerDidChangeNotification, object: nil)
        
        NotificationCenter.default.addObserver(self, selector: #selector(PDFPageDidRemoveAnnotationNotification), name: NSNotification.Name.CPDFPageDidRemoveAnnotation, object: nil)
        
        if let configuration = self.configuration, !configuration.mainToolbarVisible {
            self.navigationController?.setNavigationBarHidden(true, animated: false)
        }
    }
    
    func initAnnotationBar() {
        if(self.pdfListView != nil) {
            self.annotationManage = CAnnotationManage.init(pdfListView: self.pdfListView!)
            self.annotationBar = CPDFAnnotationToolBar.init(annotationManage: self.annotationManage!)
        }
        
        var height:CGFloat = 44.0
        if #available(iOS 11.0, *) {
            height += self.view.safeAreaInsets.bottom
        }
        
        self.annotationBar?.frame = CGRect(x: 0, y: self.view.frame.size.height - height, width: self.view.frame.size.width, height: height)
        self.annotationBar?.delegate = self
        self.annotationBar?.parentVC = UIApplication.presentedViewController()
        if(self.annotationBar != nil) {
            self.view.addSubview(self.annotationBar!)
        }
    }
    
    func initWithEditTool() {
        if self.toolBar == nil && self.pdfListView != nil {
            self.toolBar = CPDFEditToolBar.init(pdfView: self.pdfListView!)
        }
        
        self.toolBar?.delegate = self
        if(toolBar != nil) {
            self.view.addSubview(self.toolBar!)
        }
    }
    
    func initWithFormTool() {
        if self.formBar == nil {
            self.formBar = CPDFFormToolBar.init(annotationManage: self.annotationManage)
        }
        
        self.formBar?.delegate = self
        self.formBar?.parentVC = UIApplication.presentedViewController()
        if(formBar != nil) {
            self.view.addSubview(self.formBar!)
        }
    }
    
    func initDigitalSignatureBar() {
        self.digitalSignatureBar = CPDFDigitalSignatureToolBar(pdfListView: self.pdfListView!)
        
        var height: CGFloat = 60.0
        if #available(iOS 11.0, *) {
            height += self.view.safeAreaInsets.bottom
        }
        
        self.digitalSignatureBar?.delegate = self
    }
    
    deinit {
#if DEBUG
        print("====CPDFViewController==deinit")
#endif
    }
    
    /// Scene-based replacement for the deprecated (iOS 13) UIApplication.statusBarOrientation.
    /// The orientation is read from the owning window scene, then from a foreground scene.
    private var currentInterfaceOrientation: UIInterfaceOrientation {
        var orientation: UIInterfaceOrientation = .unknown
        let windowScenes = UIApplication.shared.connectedScenes.compactMap { $0 as? UIWindowScene }
        let scene = viewIfLoaded?.window?.windowScene
            ?? windowScenes.first { $0.activationState == .foregroundActive }
            ?? windowScenes.first { $0.activationState == .foregroundInactive }
            ?? windowScenes.first
        if let scene = scene {
            if #available(iOS 16.0, *) {
                orientation = scene.effectiveGeometry.interfaceOrientation
            } else {
                orientation = scene.interfaceOrientation
            }
        }
        if orientation == .unknown {
            // No scene orientation available yet: infer from the window or screen aspect ratio.
            let size = viewIfLoaded?.window?.bounds.size ?? scene?.screen.bounds.size ?? viewIfLoaded?.bounds.size ?? .zero
            orientation = size.width > size.height ? .landscapeRight : .portrait
        }
        return orientation
    }

    /// Whether to use the landscape layout. Follows the window's actual shape (iPad split view,
    /// windowed mode, foldable displays) rather than the device orientation; falls back to the
    /// interface orientation only when the view is not in a window yet.
    private var isLandscapeLayout: Bool {
        if let size = viewIfLoaded?.window?.bounds.size, size.width > 0, size.height > 0 {
            return size.width > size.height
        }
        return currentInterfaceOrientation.isLandscape
    }

    public override func viewDidLayoutSubviews() {
        super.viewDidLayoutSubviews()
        
        if self.popMenu?.superview != nil {
            var menuCout:Float = Float(self.configuration?.showMoreItems.count ?? 0)
            if self.isLandscapeLayout {
                if menuCout > 6.0 {
                    menuCout = 6.5
                }
            }

            let menuWidth = (self.popMenu?.contentView as? CPDFPopMenuView)?.preferredWidth() ?? 250

            if #available(iOS 11.0, *) {
                self.popMenu?.showMenu(in: CGRect(x: self.view.frame.size.width - self.view.safeAreaInsets.right - menuWidth, y: (self.navigationController?.navigationBar.frame)?.maxY ?? 0, width: menuWidth, height: CGFloat(menuCout * 45) + 20))
            } else {
                self.popMenu?.showMenu(in: CGRect(x: self.view.frame.size.width - menuWidth, y: (self.navigationController?.navigationBar.frame)?.maxY ?? 0, width: menuWidth, height: CGFloat(menuCout * 45) + 20))
            }
        }
        
        var height: CGFloat = 44.0
        
        if #available(iOS 11.0, *) {
            height += self.view.safeAreaInsets.bottom
        }
        
        if let configuration = self.configuration, configuration.navbarDisplayState == .never {
            height = 0
        }
        
        var bottomHeight: CGFloat = 0
        
        if functionTypeState == .annotation {
            if self.isNavigationBarHidden == false {
                if(self.annotationBar != nil) {
                    self.annotationBar?.frame = CGRect(x: 0, y: self.view.frame.size.height - height, width: self.view.frame.size.width, height: height)
                }
                bottomHeight = self.annotationBar?.frame.size.height ?? 0
            } else {
                if (self.pdfListView?.annotationMode != .ink && self.pdfListView?.annotationMode != .eraser) {
                    if(self.annotationBar != nil) {
                        var frame = self.annotationBar?.frame ?? CGRect.zero
                        frame.origin.y = self.view.bounds.size.height
                        self.annotationBar?.frame = frame
                    }
                    bottomHeight = 0
                } else {
                    if(self.annotationBar != nil) {
                        self.annotationBar?.frame = CGRect(x: 0, y: self.view.frame.size.height - height, width: self.view.frame.size.width, height: height)
                    }
                    bottomHeight = self.annotationBar?.frame.size.height ?? 0
                }
            }
            
        } else if functionTypeState == .edit {
            self.toolBar?.frame = CGRect(x: 0, y: self.view.frame.size.height - height, width: self.view.frame.size.width, height: height)
            bottomHeight = self.toolBar?.frame.size.height ?? 0
        } else if functionTypeState == .form {
            if self.isNavigationBarHidden == false {
                if(self.formBar != nil) {
                    self.formBar?.frame = CGRect(x: 0, y: self.view.frame.size.height - height, width: self.view.frame.size.width, height: height)
                }
                bottomHeight = self.formBar?.frame.size.height ?? 0
            } else {
                if(self.formBar != nil) {
                    var frame = self.formBar?.frame ?? CGRect.zero
                    frame.origin.y = self.view.bounds.size.height
                    self.formBar?.frame = frame
                }
                bottomHeight = 0
            }
        } else if (functionTypeState == .signature) {
            if digitalSignatureBar?.superview != nil {
                if self.isNavigationBarHidden == false {
                    digitalSignatureBar?.frame = CGRect(x: 0, y: self.view.frame.size.height - height, width: self.view.frame.size.width, height: height)
                    bottomHeight = digitalSignatureBar?.frame.height ?? 0
                } else {
                    var frame = digitalSignatureBar?.frame ?? CGRect.zero
                    frame.origin.y = self.view.bounds.size.height
                    digitalSignatureBar?.frame = frame
                    bottomHeight = 0
                }
            }
        }
        
        height = self.navigationController?.navigationBar.frame.maxY ?? 0
        if self.signtureViewController.view.superview != nil {
            self.signtureViewController.view.frame = CGRect(x: 0, y: height, width: self.view.frame.size.width, height: 44.0)
        }
        
        if CPDFKitConfig.sharedInstance().displayDirection() == .vertical {
            var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
            inset.bottom = 10 + bottomHeight
            self.pdfListView?.documentView().contentInset = inset
        } else {
            var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
            inset.bottom = 0
            self.pdfListView?.documentView().contentInset = inset
        }
    }
    
    // MARK: - Public Methods
    
    open override func selectDocumentRefresh() {
        if self.functionTypeState == .annotation {
            self.pdfListView?.setAnnotationMode(.CPDFViewAnnotationModenone)
            self.annotationBar?.updatePropertiesButtonState()
            self.annotationBar?.reloadData()
            self.annotationBar?.updateUndoRedoState()
        } else if self.functionTypeState == .form {
            self.formBar?.initUndoRedo()
        }
    }
    
    open override func reloadDocument(withFilePath filePath: String, password: String?, completion: @escaping (Bool) -> Void) {
        navigationController?.view.isUserInteractionEnabled = false
        if loadingView.superview == nil {
            view.addSubview(self.loadingView)
        }
        self.loadingView.startAnimating()
        
        DispatchQueue.global(qos: .default).async {
            let url = URL(fileURLWithPath: filePath)
            let document = CPDFDocument(url: url)
            if document?.isLocked == true {
                document?.unlock(withPassword: password)
            }
            
            DispatchQueue.main.asyncAfter(deadline: .now() + 0.1) {
                self.navigationController?.view.isUserInteractionEnabled = true
                self.loadingView.stopAnimating()
                self.loadingView.removeFromSuperview()
                
                if let error = document?.error, error._code != CPDFDocumentPasswordError {
                    let okAction = UIAlertAction(title: NSLocalizedString("OK", comment: ""), style: .default) { _ in
                        self.navigationController?.popViewController(animated: true)
                    }
                    let alert = UIAlertController(title: "", message: NSLocalizedString("Sorry PDF Reader Can't open this pdf file!", comment: ""), preferredStyle: .alert)
                    alert.addAction(okAction)
                    UIApplication.presentedViewController()?.present(alert, animated: true, completion: nil)
                    completion(false)
                } else {
                    self.pdfListView?.layoutSubviews()
                    self.pdfListView?.document = document
                    if  let defaultPageIndex = self.configuration?.defaultPageIndex, defaultPageIndex > 0  {
                        self.pdfListView?.go(toPageIndex: defaultPageIndex, animated: false)
                    }
                    completion(true)
                }
            }
        }
        
    }
    
    open override func setTitleRefresh() {
        if self.functionTypeState == .edit {
            self.enterEditMode()
        } else if self.functionTypeState == .viewer {
            self.enterViewerMode()
        } else if self.functionTypeState == .annotation {
            self.enterAnnotationMode()
        } else if self.functionTypeState == .form {
            self.enterFormMode()
        } else if self.functionTypeState == .signature {
            self.enterSignatureMode()
        }
    }
    
    func tagString() -> String {
        let formatter = DateFormatter()
        formatter.dateFormat = "YYYY-MM-ddHH:mm:ssSS"
        let dateString = formatter.string(from: Date())
        return dateString
    }
    
    func writeSignatureToWidget(_ widget: CPDFSignatureWidgetAnnotation, PKCS12Cert path: String, password: String, config: CPDFSignatureConfig, lockDocument isLock: Bool) {
        let writeDirectoryPath = SIGNATURESFOLDER
        
        if !FileManager.default.fileExists(atPath: writeDirectoryPath) {
            try? FileManager.default.createDirectory(at: URL(fileURLWithPath: writeDirectoryPath), withIntermediateDirectories: true)
        }
    
        let documentURL = self.pdfListView?.document.documentURL
        let documentName = documentURL?.lastPathComponent.components(separatedBy: ".").first ?? ""
        let writeFilePath = writeDirectoryPath + "/" + "\(documentName)_Widget_\(tagString()).pdf"
        
        
        if FileManager.default.fileExists(atPath: writeFilePath) {
            try? FileManager.default.removeItem(at: URL(fileURLWithPath: writeFilePath))
        }
        
        var locationStr = ""
        var reasonStr = "\(NSLocalizedString("none", comment: ""))"
        
        for item in config.contents {
            if item.key == "Reason" {
                reasonStr = "\(String(describing: item.value))"
            } else if item.key == "Location" {
                locationStr = item.value
            }
        }
        
        let permissions: CPDFSignaturePermissions = isLock ? .forbidChange : .none
        
        let isSuccess = self.pdfListView?.document.writeSignature(to: URL(fileURLWithPath: writeFilePath), withWidget: widget, pkcs12Cert: path, password: password, location: locationStr, reason: reasonStr, permissions: permissions) ?? false
        
        if isSuccess {
            DispatchQueue.main.asyncAfter(deadline: .now() + 0.3) {
                if FileManager.default.fileExists(atPath: writeFilePath) {
                    self.reloadDocument(withFilePath: writeFilePath, password: nil, completion: { result in
                        // Handle the completion as needed
                    })
                }
            }
        }
    }
    
    open func changeEditModeType(_ type: CEditingLoadType) {
        if pdfListView?.isEditing() == true {
            pdfListView?.changeEditingLoadType(type)
            if type == [.text] {
                pdfListView?.setShouAddEdit(.text)
                self.editMode = .text
                self.toolBar?.editToolBarSelectType = .text
            } else if type == [.image] {
                pdfListView?.setShouAddEdit(.image)
                self.editMode = .image
                self.toolBar?.editToolBarSelectType = .image
            } else {
                pdfListView?.setShouAddEdit([])
                self.editMode = .all
                self.toolBar?.editToolBarSelectType = .all
            }
            
            self.toolBar?.updateButtonState()
        }
        
    }
    
    // MARK: - Mode Change Methods
    
    open func enterEditMode() {
        if (self.pdfListView?.isEditFormText() == true) {
            self.pdfListView?.commitEditFormText()
        }
        self.functionTypeState = .edit

        self.selectDocumentRefresh()
        
        self.toolBar?.isHidden = !(self.configuration?.contentEditorToolbarVisible ?? true)
        self.annotationBar?.isHidden = true
        self.formBar?.isHidden = true
        self.digitalSignatureBar?.isHidden = true
        
        self.pdfListView?.isHideBottomBar = !(self.configuration?.contentEditorToolbarVisible ?? true)
        
        self.pdfListView?.setToolModel(.edit)
        
        if CPDFEditMode.text == self.toolBar?.editToolBarSelectType {
            self.pdfListView?.beginEditingLoadType(.text)
            self.pdfListView?.setShouAddEdit(.text)
        } else if CPDFEditMode.image == self.toolBar?.editToolBarSelectType {
            self.pdfListView?.beginEditingLoadType(.image)
            self.pdfListView?.setShouAddEdit(.image)
        } else {
            self.pdfListView?.beginEditingLoadType([.text, .image, .path])
            self.pdfListView?.setShouAddEdit([])
        }
        
        self.navigationTitle = NSLocalizedString("Content Editor", comment: "")
        self.titleButton?.setTitle(self.navigationTitle as String?, for: .normal)
        
        self.pdfListView?.changeEditingLoadType([.text, .image, .path])
        self.pdfListView?.setShouAddEdit([])
        
        self.toolBar?.editToolBarSelectType = .all
        self.toolBar?.updateButtonState()
        
        var frame = self.toolBar?.frame ?? CGRect.zero
        frame.origin.y = self.view.bounds.size.height - frame.size.height
        self.toolBar?.frame = frame
        
        if digitalSignatureBar?.superview != nil {
            digitalSignatureBar?.removeFromSuperview()
        }
        
        self.viewDidLayoutSubviews()
    }
    
    open func enterAnnotationMode() {
        if (self.pdfListView?.isEditFormText() == true) {
            self.pdfListView?.commitEditFormText()
        }
        self.functionTypeState = .annotation

        self.toolBar?.isHidden = true
        self.annotationBar?.isHidden = !(self.configuration?.annotationToolbarVisible ?? true)
        self.formBar?.isHidden = true
        self.digitalSignatureBar?.isHidden = true
        
        if pdfListView?.isEditing() == true {
            if pdfListView?.isEdited() == true {
                    self.pdfListView?.commitEditing()
                    self.pdfListView?.endOfEditing()

            } else {
                    self.pdfListView?.endOfEditing()
            }
        }
        
        self.pdfListView?.isHideBottomBar = !(self.configuration?.annotationToolbarVisible ?? true)
        self.pdfListView?.setToolModel(.annotation)
        self.navigationTitle = NSLocalizedString("Annotation", comment: "")
        self.titleButton?.setTitle(self.navigationTitle as String?, for: .normal)
        
        
        var frame = self.annotationBar?.frame ?? CGRect.zero
        frame.origin.y = self.view.bounds.size.height - frame.size.height
        self.annotationBar?.frame = frame
        
        if CPDFKitConfig.sharedInstance().displayDirection() == .vertical {
            var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
            inset.bottom = 10 + (self.annotationBar?.frame.size.height ?? 0)
            self.pdfListView?.documentView().contentInset = inset
        } else {
            var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
            inset.bottom = 0
            self.pdfListView?.documentView().contentInset = inset
        }
        
        if digitalSignatureBar?.superview != nil {
            digitalSignatureBar?.removeFromSuperview()
        }
        
        self.viewDidLayoutSubviews()
    }
    
    open func enterViewerMode() {
        self.functionTypeState = .viewer
        
        self.toolBar?.isHidden = true
        self.formBar?.isHidden = true
        self.annotationBar?.isHidden = true
        self.digitalSignatureBar?.isHidden = true
        
        self.annotationBar?.annotationToolBarSwitch(.CPDFViewAnnotationModenone)
        
        if pdfListView?.isEditing() == true {
            if pdfListView?.isEdited() == true {
                    self.pdfListView?.commitEditing()
                    self.pdfListView?.endOfEditing()
            } else {
                    self.pdfListView?.endOfEditing()
            }
        }
        
        pdfListView?.isSignState = false
        self.pdfListView?.setToolModel(.viewer)
        self.navigationTitle = NSLocalizedString("Viewer", comment: "")
        self.titleButton?.setTitle(self.navigationTitle as String?, for: .normal)
        
        var frame = self.annotationBar?.frame ?? CGRect.zero
        frame.origin.y = self.view.bounds.size.height
        self.annotationBar?.frame = frame
        
        if CPDFKitConfig.sharedInstance().displayDirection() == .vertical {
            var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
            inset.bottom = 0
            self.pdfListView?.documentView().contentInset = inset
        } else {
            var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
            inset.bottom = 0
            self.pdfListView?.documentView().contentInset = inset
        }
        
        if digitalSignatureBar?.superview != nil {
            digitalSignatureBar?.removeFromSuperview()
        }
        
        self.viewDidLayoutSubviews()
    }
    
    open func enterFormMode() {
        if (self.pdfListView?.isEditFormText() == true) {
            self.pdfListView?.commitEditFormText()
        }
        self.functionTypeState = .form

        self.toolBar?.isHidden = true
        self.annotationBar?.isHidden = true
        self.formBar?.isHidden = !(self.configuration?.formToolbarVisible ?? true)
        self.digitalSignatureBar?.isHidden = true
        
        if pdfListView?.isEditing() == true {
            if pdfListView?.isEdited() == true {
                    self.pdfListView?.commitEditing()
                    self.pdfListView?.endOfEditing()

            } else {
                    self.pdfListView?.endOfEditing()
            }
        }
        
        self.pdfListView?.isHideBottomBar = !(self.configuration?.formToolbarVisible ?? true)
        pdfListView?.setToolModel(.form)
        self.navigationTitle = NSLocalizedString("Form", comment: "")
        titleButton?.setTitle(navigationTitle as String?, for: .normal)
        
        var frame = self.formBar?.frame ?? CGRect.zero
        frame.origin.y = view.bounds.size.height - frame.size.height
        self.formBar?.frame = frame
        
        if CPDFKitConfig.sharedInstance().displayDirection() == .vertical {
            var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
            inset.bottom = 10 + (self.formBar?.frame.size.height ?? 0)
            self.pdfListView?.documentView().contentInset = inset
        } else {
            var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
            inset.bottom = 0
            self.pdfListView?.documentView().contentInset = inset
        }
        
        if digitalSignatureBar?.superview != nil {
            digitalSignatureBar?.removeFromSuperview()
        }
        
        self.viewDidLayoutSubviews()
    }
    
    open func enterSignatureMode() {
        if (self.pdfListView?.isEditFormText() == true) {
            self.pdfListView?.commitEditFormText()
        }
        self.functionTypeState = .signature

        self.toolBar?.isHidden = true
        self.formBar?.isHidden = true
        self.annotationBar?.isHidden = true
        self.digitalSignatureBar?.isHidden = !(self.configuration?.signatureToolbarVisible ?? true)
        
        if pdfListView?.isEditing() == true {
            if pdfListView?.isEdited() == true {
                    self.pdfListView?.commitEditing()
                    self.pdfListView?.endOfEditing()

            } else {
                    self.pdfListView?.endOfEditing()
            }
        }
        
        self.pdfListView?.isHideBottomBar = !(self.configuration?.signatureToolbarVisible ?? true)
        if isSelctSignature {
            pdfListView?.setToolModel(.form)
        } else {
            pdfListView?.isSignState = true
            pdfListView?.setToolModel(.viewer)
        }
        
        self.digitalSignatureBar?.updateButtonState()
        
        if digitalSignatureBar != nil {
            view.addSubview(digitalSignatureBar!)
        }
        
        if self.digitalSignatureBar?.superview != nil {
            self.digitalSignatureBar?.updateStatusWith(signatures: self.signatures)
        }
        
        navigationTitle = NSLocalizedString("Signatures", comment: "")
        titleButton?.setTitle(navigationTitle as String?, for: .normal)
        
        var tPosY: CGFloat = 0
        var tBottomY: CGFloat = 0
        var frame = digitalSignatureBar?.frame ?? .zero
        frame.origin.y = view.bounds.size.height - frame.size.height
        digitalSignatureBar?.frame = frame
        
        tBottomY = digitalSignatureBar?.frame.size.height ?? 0
        if let signtureViewControllerView = signtureViewController.view {
            if signtureViewControllerView.frame.height > 44.0 {
                tPosY = 0
            } else {
                tPosY = signtureViewControllerView.frame.height
            }
           
        }
        
        if CPDFKitConfig.sharedInstance().displayDirection() == .vertical {
            var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
            inset.bottom = 10 + tBottomY
            inset.top = tPosY
            self.pdfListView?.documentView().contentInset = inset
        } else {
            var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
            inset.bottom = 0
            self.pdfListView?.documentView().contentInset = inset
        }
        
    }
    
    override public func enterPDFSnipImageMode() {
        super.enterPDFSnipImageMode()
        self.pdfListView?.scrollEnabled = false
        
        if .annotation == functionTypeState {
            if !(self.isNavigationBarHidden) {
                self.navigationController?.setNavigationBarHidden(true, animated: true)
                self.isNavigationBarHidden = true
                UIView.animate(withDuration: 0.3) {
                    var frame = self.annotationBar?.frame ?? CGRect.zero
                    frame.origin.y = self.view.bounds.size.height
                    self.annotationBar?.frame = frame
                    self.pdfListView?.pageSliderView?.alpha = 0.0
                    self.annotationBar?.topToolBar?.alpha = 0.0
                    self.annotationBar?.drawPencilFuncView?.alpha = 0.0
                    
                    self.searchToolbar?.alpha = 0.0
                    
                    if self.signtureViewController.view.superview != nil {
                        self.signtureViewController.view?.alpha = 0.0
                    }
                }
            }
        } else if(.form == functionTypeState) {
            if !(self.isNavigationBarHidden) {
                self.navigationController?.setNavigationBarHidden(true, animated: true)
                self.isNavigationBarHidden = true
                UIView.animate(withDuration: 0.3) {
                    var frame = self.formBar?.frame ?? CGRect.zero
                    frame.origin.y = self.view.bounds.size.height
                    self.formBar?.frame = frame
                    self.pdfListView?.pageSliderView?.alpha = 0.0
                    
                    self.searchToolbar?.alpha = 0.0
                    if self.signtureViewController.view.superview != nil {
                        self.signtureViewController.view?.alpha = 0.0
                    }
                }
            }
        } else if(.signature == functionTypeState) {
            if !(self.isNavigationBarHidden) {
                self.navigationController?.setNavigationBarHidden(true, animated: true)
                self.isNavigationBarHidden = true
                UIView.animate(withDuration: 0.3) {
                    var frame = self.digitalSignatureBar?.frame ?? CGRect.zero
                    frame.origin.y = self.view.bounds.size.height
                    self.digitalSignatureBar?.frame = frame
                    self.pdfListView?.pageSliderView?.alpha = 0.0
                    self.signtureViewController.view?.alpha = 0.0
                }
                self.searchToolbar?.alpha = 0.0
            }
        } else {
            if !(self.isNavigationBarHidden) {
                self.navigationController?.setNavigationBarHidden(true, animated: true)
                self.isNavigationBarHidden = true
                UIView.animate(withDuration: 0.3) {
                    self.pdfListView?.pageSliderView?.alpha = 0.0
                    self.searchToolbar?.alpha = 0.0
                }
            }
        }
    }
    
    public func exitPDFSnipImageMode() {
        self.pdfListView?.exitSnipImage()
    }
    
    public func enterPrintState() {
       let printController = UIPrintInteractionController.shared
       
       let printInfo = UIPrintInfo(dictionary: nil)
       printInfo.outputType = .general
       printController.printInfo = printInfo
       
        printController.printingItem = self.pdfListView?.document.documentURL
       
       printController.present(animated: true, completionHandler: nil)
    }
    
    // MARK: - Action
    
    @objc open override func buttonItemClicked_Bota(_ button: UIButton?) {
        self.popMenu?.hideMenu()
        let navArrays: [CPDFBOTATypeState] = configuration?.botaTabs ?? []
        if(self.pdfListView != nil) {
            let botaViewController = CPDFBOTAViewController(customizeWith: self.pdfListView!, navArrays: navArrays)
            botaViewController.delegate = self
            let navController = CNavigationController(rootViewController: botaViewController)
            navController.modalPresentationStyle = .fullScreen
            UIApplication.presentedViewController()?.present(navController, animated: true, completion: nil)
        }
    }
    
    @objc open override func titleButtonClickd(_ button :UIButton) {
        if configuration?.availableViewModes.count ?? 0 < 2 {
            return
        }
        
        let toolsVc = CPDFToolsViewController(Configuration: configuration ?? CPDFConfiguration())
        toolsVc.delegate = self;
        let presentationController = AAPLCustomPresentationController.init(presentedViewController: toolsVc, presenting: self)
        toolsVc.transitioningDelegate = presentationController
        UIApplication.presentedViewController()?.present(toolsVc, animated: true)
    }
    
    open override func buttonItemClicked_thumbnail(_ sender: UIButton) {
        self.popMenu?.hideMenu()
        
        let userDefaults = UserDefaults.standard
        let isOnlyThumbnail = userDefaults.bool(forKey: "CThumbnailIsOnlyKey")
        
        if self.pdfListView?.activeAnnotations?.count ?? 0 > 0 {
            self.pdfListView?.updateActiveAnnotations([])
            self.pdfListView?.setNeedsDisplayForVisiblePages()
        }
        
        if (self.pdfListView?.isEditing() == true) {
            DispatchQueue.global(qos: .default).async {
                if self.pdfListView?.isEdited() == true {
                    self.pdfListView?.commitEditing()
                }
                DispatchQueue.main.async {
                    self.pdfListView?.endOfEditing()
                    self.enterThumbnail(isOnlyThumbnail)
                }
            }
        } else {
            enterThumbnail(isOnlyThumbnail)
        }
    }
    
    open override func buttonItemClicked_Search(_ button: UIButton?) {
        self.popMenu?.hideMenu()
        
        let shouldShowSearchNavigationBar = {
            guard let configuration = self.configuration else {
                return false
            }
            return configuration.navbarDisplayState == .never || !configuration.mainToolbarVisible
        }()
        
        if shouldShowSearchNavigationBar {
            self.navigationController?.setNavigationBarHidden(false, animated: false)
            self.isNavigationBarHidden = false
        }
        self.searchToolbar?.alpha = 1.0
        
        super.buttonItemClicked_Search(button)
        
        if shouldShowSearchNavigationBar {
            self.navigationController?.setNavigationBarHidden(false, animated: false)
            self.isNavigationBarHidden = false
        }
        self.searchToolbar?.alpha = 1.0
        self.view.setNeedsLayout()
        self.view.layoutIfNeeded()
        self.annotationBar?.setSearchState(true)
        
        self.toolBar?.isHidden = true
    }
    
    open override func buttonItemClicked_searchBack(_ button: UIButton?) {
        super.buttonItemClicked_searchBack(button)
        
        let shouldRestoreHiddenNavigationBar =
            button != nil || self.functionTypeState != .edit
        
        if shouldRestoreHiddenNavigationBar,
           let configuration = self.configuration,
           (configuration.navbarDisplayState == .never || !configuration.mainToolbarVisible) {
            self.navigationController?.setNavigationBarHidden(true, animated: false)
        }
        
        self.annotationBar?.setSearchState(false)

        switch self.functionTypeState {
        case .edit:
            let isHidden = !(self.configuration?.contentEditorToolbarVisible ?? true)
            self.toolBar?.isHidden = isHidden
            self.pdfListView?.isHideBottomBar = isHidden
        case .annotation:
            let isHidden = !(self.configuration?.annotationToolbarVisible ?? true)
            self.annotationBar?.isHidden = isHidden
            self.pdfListView?.isHideBottomBar = isHidden
        case .form:
            let isHidden = !(self.configuration?.formToolbarVisible ?? true)
            self.formBar?.isHidden = isHidden
            self.pdfListView?.isHideBottomBar = isHidden
        case .signature:
            let isHidden = !(self.configuration?.signatureToolbarVisible ?? true)
            self.digitalSignatureBar?.isHidden = isHidden
            self.pdfListView?.isHideBottomBar = isHidden
        case .viewer, .pageEdit:
            self.pdfListView?.isHideBottomBar = true
        }
    }
    
    open override func enterThumbnail(_ isOnlyThumbnail: Bool) {
        if(self.pdfListView != nil) {
            let pageEditViewController = CPDFPageEditViewController(pdfView: self.pdfListView!, isOnlyThumbnail: isOnlyThumbnail)
            pageEditViewController.pageEditDelegate = self
            let navController = CNavigationController(rootViewController: pageEditViewController)
            navController.modalPresentationStyle = .fullScreen
            UIApplication.presentedViewController()?.present(navController, animated: true, completion: nil)
        }
    }
    
    public func openEditPropertiesForAera(_ editArea: CPDFEditArea) {
        if let editingArea = self.pdfListView?.editingArea() {
            if editArea == editingArea {
                self.showMenuList()
            }
        }
    }
    
    func showMenuList() {
        if self.pdfListView != nil {
            let baseVC = CPDFEditViewController(pdfView: self.pdfListView!)
            baseVC.editMode = self.editMode
            baseVC.dismissCallback = { [weak self] editMode in
                guard let self = self else { return }
                self.delegate?.PDFViewBaseControllerEditPropertyDialogDismissed?(self, forEditMode: editMode)
            }
            
            if (self.editMode == .text || self.editMode == .image) &&
                self.pdfListView?.editStatus() != CEditingSelectState(rawValue: 0) {
                let presentationController = AAPLCustomPresentationController.init(presentedViewController: baseVC, presenting: self)
                baseVC.transitioningDelegate = presentationController
                UIApplication.presentedViewController()?.present(baseVC, animated: true, completion: nil)
                
            } else if .text == self.pdfListView?.shouAddEditAreaType() {
                baseVC.editMode = CPDFEditMode.text
                let presentationController = AAPLCustomPresentationController.init(presentedViewController: baseVC, presenting: self)
                baseVC.transitioningDelegate = presentationController
                UIApplication.presentedViewController()?.present(baseVC, animated: true, completion: nil)
            }
        }
    }
    
    // MARK: - CPDFViewDelegate
    
    open override func pdfViewPerformURL(_ pdfView: CPDFView, withContent content: String!) {
        let url = URL.init(string: content)
        if(url != nil) {
            UIApplication.shared.open(url!, options: [:]) { success in
                if !success {
                    // Handle the failure to open settings
                }
            }
        }
    }
    
    open override func pdfViewEditingSelectStateDidChanged(_ pdfView: CPDFView) {
        if pdfView.editingArea() is CPDFEditImageArea {
            self.editMode = .image
        } else if pdfView.editingArea() is CPDFEditTextArea {
            self.editMode = .text
        }
        self.toolBar?.updateButtonState()
    }
    
    open override func pdfViewShouldBeginEditing(_ pdfView: CPDFView, textView: UITextView, for annotation: CPDFFreeTextAnnotation) {
        let keyboardToolbar = CPDFKeyboardToolbar(frame: CGRect(x: 0, y: 0, width: self.view.bounds.size.width, height: 50))
        keyboardToolbar.delegate = self
        keyboardToolbar.bindToTextView(textView)
    }
    
    open override func pdfViewEditingAddTextArea(_ pdfView: CPDFView, add page: CPDFPage, add rect: CGRect) {
        if configuration?.enableCreateEditTextInput == false {
            return
        }
        
        var fontColor = CPDFTextProperty.shared.fontColor
        var red: CGFloat = 0, green: CGFloat = 0, blue: CGFloat = 0, alpha: CGFloat = 0
        fontColor?.getRed(&red, green: &green, blue: &blue, alpha: &alpha)
        fontColor = UIColor(red: red, green: green, blue: blue, alpha: CPDFTextProperty.shared.textOpacity)
            
        let cfont = CPDFFont(familyName: CPDFTextProperty.shared.fontNewFamilyName, fontStyle: CPDFTextProperty.shared.fontNewStyle)
        var font = UIFont.init(name: CPDFFont.convertAppleFont(cfont) ?? "Helvetica", size: 10)
        if font == nil {
            font = UIFont(name: "Helvetica-Oblique", size: 10)
        }
        
        let atributes = CEditAttributes()
        atributes.font = font ?? UIFont()
        atributes.fontColor = fontColor ?? .black
        atributes.isBold = false
        atributes.isItalic = false
        atributes.fontSize = CPDFTextProperty.shared.fontSize
        atributes.alignment = CPDFTextProperty.shared.textAlignment
        
        self.pdfListView?.createStringBounds(rect, with: atributes, page: page)
    }
    
    open override func pdfViewEditingAddImageArea(_ pdfView: CPDFView, add page: CPDFPage, add rect: CGRect) {
        if configuration?.enableCreateImagePickerDialog == false {
            return
        }
        
        self.addImageRect = rect
        self.addImagePage = page
        guard let document = pdfView.document else { return }
        let pageIndex = document.index(for: page)
        CPDFPhotoPicker.present(from: UIApplication.presentedViewController()) { [weak self] url in
            defer { CPDFPhotoPicker.removeTemporaryFile(url) }
            guard let url = url, self?.pdfListView?.document === document, document.page(at: pageIndex) === page else { return }
            self?.insertPickedImage(url: url, page: page, target: rect)
        }
    }
    
    open func pdfEditingViewEditingAreaSelect(_ pdfView: CPDFView, cpdfEditArea editArea: CPDFEditArea, isSelected: Bool) {
        self.delegate?.PDFViewBaseControllerEditingAreaSelect?(self, forEditingArea: editArea, isSelected: isSelected)
    }
    
    open func pdfEditingViewEditingAreaCreate(forText pdfView: CPDFView, cpdfEditArea editArea: CPDFEditArea, cpdfEditAttributes attributes: CEditAttributes?) {
        self.delegate?.PDFViewBaseControllerEditingAreaAdded?(self, forEditingArea: editArea, withAttributes: attributes)
    }
    
    open func pdfEditingViewEditingAreaCreate(forImage pdfView: CPDFView, cpdfEditArea editArea: CPDFEditArea) {
        self.delegate?.PDFViewBaseControllerEditingAreaAdded?(self, forEditingArea: editArea, withAttributes: nil)
    }
    
    open override func pdfViewCurrentPageDidChanged(_ pdfView: CPDFView?) {
        let editingArea = pdfView?.editingArea()
        if editingArea is CPDFEditImageArea {
            self.editMode = .image
        } else if editingArea is CPDFEditTextArea {
            self.editMode = .text
        }
        
        self.toolBar?.updateButtonState()
        super.pdfViewCurrentPageDidChanged(self.pdfListView)
    }
    
    open override func pdfViewWillBeginDragging(_ pdfView: CPDFView?) {
        
    }
    
    open override func pdfViewDocumentDidLoaded(_ pdfView: CPDFView!) {
        super.pdfViewDocumentDidLoaded(pdfView)
        
        let cout = self.pdfListView?.document.pageCount ?? 0
        if cout == 1 {
            self.pdfListView?.pageSliderView?.isHidden = true
        } else if cout > 1 {
            self.pdfListView?.pageSliderView?.isHidden = false
        }
        
        if self.digitalSignatureBar?.superview != nil {
            self.digitalSignatureBar?.updateStatusWith(signatures: self.signatures)
        }
        
        if self.signtureViewController.view.superview != nil {
            verifySignature()
        }
        
    }
    
    public func pdfViewPerformPencilToolHidden(_ pdfView: CPDFView) {
        if let annotationMode = self.pdfListView?.annotationMode, annotationMode == .pencilDrawing {
            self.annotationBar?.annotationToolBarSwitch(.CPDFViewAnnotationModenone)
            self.annotationBar?.drawPencilFuncView?.removeFromSuperview()
            self.annotationBar?.drawPencilFuncView = nil
            self.annotationBar?.drawPencilFuncView?.delegate = nil
            
        }
    }

    // MARK: - CPDFListViewDelegate
    
    open override func PDFListViewPerformTouchEnded(_ pdfListView: CPDFListView) {
        delegate?.PDFViewBaseControllerTouchEnded?(self)
        
        if let configuration = self.configuration, configuration.navbarDisplayState == .never || configuration.navbarDisplayState == .always {
            return
        }

        if .annotation == functionTypeState {
            if self.isNavigationBarHidden {
                if let configuration = self.configuration, !configuration.mainToolbarVisible {
                    self.navigationController?.setNavigationBarHidden(false, animated: false)
                    self.isNavigationBarHidden = false
                } else {
                    self.navigationController?.setNavigationBarHidden(false, animated: true)
                    self.isNavigationBarHidden = false
                }
            
                UIView.animate(withDuration: 0.3) {
                    var frame = self.annotationBar?.frame ?? CGRect.zero
                    frame.origin.y = self.view.bounds.size.height - frame.size.height
                    self.annotationBar?.frame = frame
                    self.pdfListView?.pageSliderView?.alpha = 1.0
                    self.annotationBar?.topToolBar?.alpha = 1.0
                    self.annotationBar?.drawPencilFuncView?.alpha = 1.0
                    
                    self.searchToolbar?.alpha = 1.0
                    
                    if self.signtureViewController.view.superview != nil {
                        self.signtureViewController.view?.alpha = 1.0
                    }
                }
            } else {
                self.navigationController?.setNavigationBarHidden(true, animated: true)
                self.isNavigationBarHidden = true
                
                UIView.animate(withDuration: 0.3) {
                    var frame = self.annotationBar?.frame ?? CGRect.zero
                    frame.origin.y = self.view.bounds.size.height
                    self.annotationBar?.frame = frame
                    self.pdfListView?.pageSliderView?.alpha = 0.0
                    self.annotationBar?.topToolBar?.alpha = 0.0
                    self.annotationBar?.drawPencilFuncView?.alpha = 0.0
                    
                    self.searchToolbar?.alpha = 0.0
                    
                    if self.signtureViewController.view.superview != nil {
                        self.signtureViewController.view?.alpha = 0.0
                    }
                }
            }
        } else if(.form == functionTypeState) {
            if self.isNavigationBarHidden {
                if let configuration = self.configuration, !configuration.mainToolbarVisible {
                    self.navigationController?.setNavigationBarHidden(false, animated: false)
                    self.isNavigationBarHidden = false
                } else {
                    self.navigationController?.setNavigationBarHidden(false, animated: true)
                    self.isNavigationBarHidden = false
                }
                
                UIView.animate(withDuration: 0.3) {
                    var frame = self.formBar?.frame ?? CGRect.zero
                    frame.origin.y = self.view.bounds.size.height - frame.size.height
                    self.formBar?.frame = frame
                    self.pdfListView?.pageSliderView?.alpha = 1.0
                    
                    self.searchToolbar?.alpha = 1.0
                    if self.signtureViewController.view.superview != nil {
                        self.signtureViewController.view?.alpha = 1.0
                    }
                }
            } else {
                self.navigationController?.setNavigationBarHidden(true, animated: true)
                self.isNavigationBarHidden = true
                
                UIView.animate(withDuration: 0.3) {
                    var frame = self.formBar?.frame ?? CGRect.zero
                    frame.origin.y = self.view.bounds.size.height
                    self.formBar?.frame = frame
                    self.pdfListView?.pageSliderView?.alpha = 0.0
                    
                    self.searchToolbar?.alpha = 0.0
                    if self.signtureViewController.view.superview != nil {
                        self.signtureViewController.view?.alpha = 0.0
                    }
                }
            }
        } else if(.signature == functionTypeState) {
            if self.isNavigationBarHidden {
                if let configuration = self.configuration, !configuration.mainToolbarVisible {
                    self.navigationController?.setNavigationBarHidden(false, animated: false)
                    self.isNavigationBarHidden = false
                } else {
                    self.navigationController?.setNavigationBarHidden(false, animated: true)
                    self.isNavigationBarHidden = false
                }
                UIView.animate(withDuration: 0.3) {
                    var frame = self.digitalSignatureBar?.frame ?? CGRect.zero
                    frame.origin.y = self.view.bounds.size.height - frame.size.height
                    self.digitalSignatureBar?.frame = frame
                    self.pdfListView?.pageSliderView?.alpha = 1.0
                    
                    self.signtureViewController.view?.alpha = 1.0
                }
                self.searchToolbar?.alpha = 1.0
            } else {
                self.navigationController?.setNavigationBarHidden(true, animated: true)
                self.isNavigationBarHidden = true
                
                UIView.animate(withDuration: 0.3) {
                    var frame = self.digitalSignatureBar?.frame ?? CGRect.zero
                    frame.origin.y = self.view.bounds.size.height
                    self.digitalSignatureBar?.frame = frame
                    self.pdfListView?.pageSliderView?.alpha = 0.0
                    self.signtureViewController.view?.alpha = 0.0
                }
                self.searchToolbar?.alpha = 0.0

            }
        } else {
            if self.isNavigationBarHidden {
                if let configuration = self.configuration, !configuration.mainToolbarVisible {
                    self.navigationController?.setNavigationBarHidden(false, animated: false)
                    self.isNavigationBarHidden = false
                } else {
                    self.navigationController?.setNavigationBarHidden(false, animated: true)
                    self.isNavigationBarHidden = false
                }
                
                UIView.animate(withDuration: 0.3) {
                    self.pdfListView?.pageSliderView?.alpha = 1.0
                    self.searchToolbar?.alpha = 1.0

                }
            } else {
                self.navigationController?.setNavigationBarHidden(true, animated: true)
                self.isNavigationBarHidden = true
                UIView.animate(withDuration: 0.3) {
                    self.pdfListView?.pageSliderView?.alpha = 0.0
                    self.searchToolbar?.alpha = 0.0
                }
            }
        }
        
        self.delegate?.PDFViewBaseController?(self, HiddenState: self.isNavigationBarHidden)
        
        self.view.endEditing(true)
        
        if self.isNavigationBarHidden {
            pdfListView.isFullDisplay = true
            self.pdfListView?.showPageNumIndicator()
        } else {
            pdfListView.isFullDisplay = false
            self.pdfListView?.showPageNumIndicator()
        }
        
        if CPDFKitConfig.sharedInstance().displayDirection() == .vertical {
            var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
            inset.bottom = 10 + (self.annotationBar?.frame.size.height ?? 0)
            self.pdfListView?.documentView().contentInset = inset
        } else {
            var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
            inset.bottom = 0
            self.pdfListView?.documentView().contentInset = inset
        }
        self.viewDidLayoutSubviews()
        
        if let configuration = self.configuration, !configuration.mainToolbarVisible, self.searchToolbar?.superview == nil {
            self.navigationController?.setNavigationBarHidden(true, animated: false)
        }
    }
    
    open override func PDFListViewEditNote(_ pdfListView: CPDFListView, forAnnotation annotation: CPDFAnnotation) {
        if annotation is CPDFLinkAnnotation {
            self.annotationBar?.buttonItemClicked_openAnnotation(self.titleButton)
        } else if annotation is CPDFWidgetAnnotation {
            if let listBoxWidgetAnnotation = annotation as? CPDFChoiceWidgetAnnotation {
                if listBoxWidgetAnnotation.isListChoice {
                    if self.configuration?.autoShowFormPicker["showCreateListBoxOptionsDialog"] == true {
                        self.formBar?.buttonItemClicked_openOption(listBoxWidgetAnnotation)
                    } else {
                        self.delegate?.PDFViewBaseControllerAutoShowFormPicker?(self, forAnnotationMode: .formModeList, forAnnotation: listBoxWidgetAnnotation)
                    }
                } else {
                    if self.configuration?.autoShowFormPicker["showCreateComboBoxOptionsDialog"] == true {
                        self.formBar?.buttonItemClicked_openOption(listBoxWidgetAnnotation)
                    } else {
                        self.delegate?.PDFViewBaseControllerAutoShowFormPicker?(self, forAnnotationMode: .formModeCombox, forAnnotation: listBoxWidgetAnnotation)
                    }
                }
            } else if let buttonWidgetAnnotation = annotation as? CPDFButtonWidgetAnnotation {
                if self.configuration?.autoShowFormPicker["showCreatePushButtonOptionsDialog"] == true {
                    self.formBar?.buttonItemClicked_openOption(buttonWidgetAnnotation)
                } else {
                    self.delegate?.PDFViewBaseControllerAutoShowFormPicker?(self, forAnnotationMode: .formModeButton, forAnnotation: buttonWidgetAnnotation)
                }
            } else {
                self.formBar?.buttonItemClicked_openOption(annotation as! CPDFWidgetAnnotation)
            }
        } else {
            let rect:CGRect = self.pdfListView?.convert(annotation.bounds, from: annotation.page) ?? CGRect.zero
            let noteVC = CPDFNoteOpenViewController(annotation: annotation)
            noteVC.delegate = self
            noteVC.showViewController(self, inRect: rect)
        }
    }
    
    open override func PDFListViewPerformTapAnnotation(_ pdfListView: CPDFListView, forAnnotation annotation: CPDFAnnotation) {
        self.delegate?.PDFViewBaseControllerInterceptAnnotationDoAction?(self, forAnnotation: annotation)
    }
    
    open override func PDFListViewPerformFormMenuOptions(_ pdfListView: CPDFListView, forAnnotation annotation: CPDFAnnotation) {
        if annotation is CPDFLinkAnnotation {
            self.annotationBar?.buttonItemClicked_openAnnotation(self.titleButton)
        } else if annotation is CPDFWidgetAnnotation {
            if let listBoxWidgetAnnotation = annotation as? CPDFChoiceWidgetAnnotation {
                if listBoxWidgetAnnotation.isListChoice {
                    self.formBar?.buttonItemClicked_openOption(listBoxWidgetAnnotation)
                } else {
                    self.formBar?.buttonItemClicked_openOption(listBoxWidgetAnnotation)
                }
            } else if let buttonWidgetAnnotation = annotation as? CPDFButtonWidgetAnnotation {
                self.formBar?.buttonItemClicked_openOption(buttonWidgetAnnotation)
            } else {
                self.formBar?.buttonItemClicked_openOption(annotation as! CPDFWidgetAnnotation)
            }
        }
    }
    
    open override func PDFListViewChangedAnnotationType(_ pdfListView: CPDFListView, forAnnotationMode annotationMode: Int) {
        if self.pdfListView?.toolModel == .annotation {
            self.annotationBar?.reloadData()
        } else if self.pdfListView?.toolModel == .form {
            self.formBar?.reloadData()
        }
    }
    
    open override func PDFListViewPerformAddStamp(_ pdfView: CPDFListView, atPoint point: CGPoint, forPage page: CPDFPage) {
        self.annotationBar?.addStampAnnotation(withPage: page, point: point)
    }
    
    open override func PDFListViewPerformAddImage(_ pdfView: CPDFListView, atPoint point: CGPoint, forPage page: CPDFPage) {
        self.annotationBar?.addImageAnnotation(withPage: page, point: point)
    }
    
    open override func PDFListViewerTouchEndedIsAudioRecordMedia(_ pdfListView: CPDFListView) -> Bool {
        if CPDFMediaManager.sharedManager.mediaState == .audioRecord {
            return true
        }
        return false
    }
    
    open override func PDFListViewPerformCancelMedia(_ pdfView: CPDFListView, atPoint point: CGPoint, forPage page: CPDFPage) {
        CPDFMediaManager.sharedManager.mediaState = .stop
    }
    
    open override func PDFListViewPerformRecordMedia(_ pdfView: CPDFListView, atPoint point: CGPoint, forPage page: CPDFPage) {
        if  self.soundPlayBar != nil && self.soundPlayBar?.superview != nil {
            if self.soundPlayBar?.soundState == .play {
                self.soundPlayBar?.stopAudioPlay()
                self.soundPlayBar?.removeFromSuperview()
            } else if self.soundPlayBar?.soundState == .record {
                self.soundPlayBar?.stopRecord()
                self.soundPlayBar?.removeFromSuperview()
            }
        }
#if targetEnvironment(macCatalyst)
        if #available(macCatalyst 14.0, *) {
            let authStatus = AVCaptureDevice.authorizationStatus(for: .audio)
            if authStatus == .notDetermined || authStatus == .denied {
                AVCaptureDevice.requestAccess(for: .audio) { granted in
                    if granted {
                        
                    } else {
                        if let url = URL(string: UIApplication.openSettingsURLString), UIApplication.shared.canOpenURL(url) {
                            UIApplication.shared.open(url, options: [:]) { success in
                                if !success {
                                    // Handle the failure to open settings
                                }
                            }
                        }
                    }
                }
            }
            
            if authStatus == .authorized {
                let pageIndex = self.pdfListView?.document.index(for: page)
                CPDFMediaManager.sharedManager.mediaState = .audioRecord
                CPDFMediaManager.sharedManager.pageNum = Int(pageIndex ?? 0)
                CPDFMediaManager.sharedManager.ptInPdf = point
                
                self.soundPlayBar = CPDFSoundPlayBar(style:self.annotationManage?.annotStyle)
                self.soundPlayBar?.delegate = self
                if(self.pdfListView != nil) {
                    self.soundPlayBar?.show(inView: self.pdfListView!, soundState: .record)
                }
                self.soundPlayBar?.startAudioRecord()
            } else {
                return
            }
        } else {
            // Fallback on earlier versions
        }
#else
        let authStatus = AVCaptureDevice.authorizationStatus(for: .audio)
        if authStatus == .notDetermined || authStatus == .denied {
            AVCaptureDevice.requestAccess(for: .audio) { granted in
                if granted {
                    
                } else {
                    if let url = URL(string: UIApplication.openSettingsURLString), UIApplication.shared.canOpenURL(url) {
                        UIApplication.shared.open(url, options: [:]) { success in
                            if !success {
                                // Handle the failure to open settings
                            }
                        }
                    }
                }
            }
        }
        
        if authStatus == .authorized {
            let pageIndex = self.pdfListView?.document.index(for: page)
            CPDFMediaManager.sharedManager.mediaState = .audioRecord
            CPDFMediaManager.sharedManager.pageNum = Int(pageIndex ?? 0)
            CPDFMediaManager.sharedManager.ptInPdf = point
            
            self.soundPlayBar = CPDFSoundPlayBar(style:self.annotationManage?.annotStyle)
            self.soundPlayBar?.delegate = self
            if(self.pdfListView != nil) {
                self.soundPlayBar?.show(inView: self.pdfListView!, soundState: .record)
            }
            self.soundPlayBar?.startAudioRecord()
        } else {
            return
        }
#endif
    }
    
    open override func PDFListViewPerformPlay(_ pdfView: CPDFListView, forAnnotation annotation: CPDFSoundAnnotation) {
        if let filePath = annotation.mediaPath() {
            let URL = URL(fileURLWithPath: filePath)
            
            self.soundPlayBar = CPDFSoundPlayBar(style:self.annotationManage?.annotStyle)
            self.soundPlayBar?.delegate = self
            if(self.pdfListView != nil) {
                self.soundPlayBar?.show(inView: self.pdfListView!, soundState: .play)
            }
            self.soundPlayBar?.setURL(URL)
            self.soundPlayBar?.startAudioPlay()
            CPDFMediaManager.sharedManager.mediaState = .videoPlaying
        }
    }
    
    open override func PDFListViewPerformSignatureWidget(_ pdfView: CPDFListView, forAnnotation annotation: CPDFSignatureWidgetAnnotation) {
        self.signatureAnnotation = annotation
        if self.pdfListView?.toolModel == .viewer, let annotationSignature = annotation.signature(), let signers = annotationSignature.signers, signers.count > 0 {
            let vc = CPDFSigntureVerifyDetailsViewController()
            let nav = CNavigationController(rootViewController: vc)
            vc.signature = annotation.signature()
            vc.PDFListView = pdfListView
            UIApplication.presentedViewController()?.present(nav, animated: true, completion: nil)
        } else {
            let type = configuration?.signatureSelectType ?? .manual
            switch type {
            case .manual:
                let signatureTypeSelectView = CSignatureTypeSelectView(frame: view.frame, height: 216.0)
                signatureTypeSelectView.autoresizingMask = [.flexibleWidth, .flexibleHeight]
                signatureTypeSelectView.delegate = self
                signatureTypeSelectView.showinView(view)
            case .digital:
                let digitalTypeSelect = CDigitalTypeSelectView.loadFromNib()
                digitalTypeSelect.delegate = self
                digitalTypeSelect.frame = view.frame
                digitalTypeSelect.show(in: view)
            case .electronic:
                let signatureVC = CPDFSignatureViewController(style:nil)
                let presentationController = AAPLCustomPresentationController(presentedViewController: signatureVC, presenting: self)
                signatureVC.delegate = self
                signatureVC.transitioningDelegate = presentationController
                UIApplication.presentedViewController()?.present(signatureVC, animated: true, completion: nil)
            @unknown default:
                break
            }
        }
            
    }
    
    open override func PDFListViewEditProperties(_ pdfListView: CPDFListView, forAnnotation annotation: CPDFAnnotation) {
        if self.pdfListView?.toolModel == .annotation {
            if let linkAnnotation = annotation as? CPDFLinkAnnotation {
                if self.configuration?.autoShowAnnotationPicker["autoShowLinkDialog"] == true {
                    self.annotationBar?.buttonItemClicked_openAnnotation(self.titleButton)
                } else {
                    self.delegate?.PDFViewBaseControllerAutoShowAnnotationPicker?(self, forAnnotationMode: .link, forAnnotation: linkAnnotation)
                }
            } else {
                self.annotationBar?.buttonItemClicked_openAnnotation(self.titleButton)
            }
        } else if self.pdfListView?.toolModel == .form {
            self.formBar?.buttonItemClicked_open(nil)
        }
    }
    
    open override func PDFListViewContentEditProperty(_ pdfListView: CPDFListView, point: CGPoint) {
        if pdfListView.editingArea() is CPDFEditImageArea {
            self.editMode = .image
        } else if pdfListView.editingArea() is CPDFEditTextArea {
            self.editMode = .text
        }
        self.showMenuList()
        self.toolBar?.updateButtonState()
    }
    
    open override func PDFListViewPerformReply(_ pdfListView: CPDFListView, forAnnotation annotation: CPDFAnnotation) {
        self.navigationController?.setNavigationBarHidden(false, animated: false)
        self.isNavigationBarHidden = false
        UIView.animate(withDuration: 0.3) {
            var frame = self.annotationBar?.frame ?? CGRect.zero
            frame.origin.y = self.view.bounds.size.height - frame.size.height
            self.annotationBar?.frame = frame
            self.pdfListView?.pageSliderView?.alpha = 1.0
            self.annotationBar?.topToolBar?.alpha = 1.0
            self.annotationBar?.drawPencilFuncView?.alpha = 1.0
            
            self.searchToolbar?.alpha = 1.0
            
            if self.signtureViewController.view.superview != nil {
                self.signtureViewController.view?.alpha = 1.0
            }
        }
        self.viewDidLayoutSubviews()
        let addReplyViewController = CPDFAddReplyViewController(annotation: annotation)
        addReplyViewController.delegate = self
        self.navigationController?.pushViewController(addReplyViewController, animated: false)
    }
    
    open override func PDFListViewPerformViewReply(_ pdfListView: CPDFListView, forAnnotation annotation: CPDFAnnotation) {
        self.navigationController?.setNavigationBarHidden(false, animated: false)
        self.isNavigationBarHidden = false
        UIView.animate(withDuration: 0.3) {
            var frame = self.annotationBar?.frame ?? CGRect.zero
            frame.origin.y = self.view.bounds.size.height - frame.size.height
            self.annotationBar?.frame = frame
            self.pdfListView?.pageSliderView?.alpha = 1.0
            self.annotationBar?.topToolBar?.alpha = 1.0
            self.annotationBar?.drawPencilFuncView?.alpha = 1.0
            
            self.searchToolbar?.alpha = 1.0
            
            if self.signtureViewController.view.superview != nil {
                self.signtureViewController.view?.alpha = 1.0
            }
        }
        self.viewDidLayoutSubviews()
        let viewReplyViewController = CPDFViewReplyViewController(anntation: annotation)
        viewReplyViewController.delegate = self
        self.navigationController?.pushViewController(viewReplyViewController, animated: false)
    }

    open func PDFListViewExitSnip(_ pdfListView: CPDFListView) {
        self.pdfListView?.scrollEnabled = true
        
        switch self.functionTypeState {
        case .viewer:
            self.pdfListView?.setToolModel(.viewer)
        case .edit:
            self.pdfListView?.setToolModel(.edit)
        case .annotation:
            self.pdfListView?.setToolModel(.annotation)
        case .form:
            self.pdfListView?.setToolModel(.form)
        case .signature:
            if isSelctSignature {
                self.pdfListView?.setToolModel(.form)
            } else {
                self.pdfListView?.setToolModel(.viewer)
            }
        default:
            self.pdfListView?.setToolModel(.viewer)
        }
        
        // Check if the toolbar is configured to be hidden; if so, keep it hidden after exiting snip
        let shouldKeepNavBarHidden: Bool = {
            if let configuration = self.configuration,
               (configuration.navbarDisplayState == .never || !configuration.mainToolbarVisible) {
                return true
            }
            return false
        }()
        
        if .annotation == functionTypeState {
            if self.isNavigationBarHidden {
                if !shouldKeepNavBarHidden {
                    self.navigationController?.setNavigationBarHidden(false, animated: true)
                    self.isNavigationBarHidden = false
                }
                UIView.animate(withDuration: 0.3) {
                    if !shouldKeepNavBarHidden {
                        var frame = self.annotationBar?.frame ?? CGRect.zero
                        frame.origin.y = self.view.bounds.size.height - frame.size.height
                        self.annotationBar?.frame = frame
                        self.annotationBar?.topToolBar?.alpha = 1.0
                        self.annotationBar?.drawPencilFuncView?.alpha = 1.0
                        self.searchToolbar?.alpha = 1.0
                        if self.signtureViewController.view.superview != nil {
                            self.signtureViewController.view?.alpha = 1.0
                        }
                    }
                    self.pdfListView?.pageSliderView?.alpha = 1.0
                }
            }
        } else if(.form == functionTypeState) {
            if self.isNavigationBarHidden {
                if !shouldKeepNavBarHidden {
                    self.navigationController?.setNavigationBarHidden(false, animated: true)
                    self.isNavigationBarHidden = false
                }
                UIView.animate(withDuration: 0.3) {
                    if !shouldKeepNavBarHidden {
                        var frame = self.formBar?.frame ?? CGRect.zero
                        frame.origin.y = self.view.bounds.size.height - frame.size.height
                        self.formBar?.frame = frame
                        self.searchToolbar?.alpha = 1.0
                        if self.signtureViewController.view.superview != nil {
                            self.signtureViewController.view?.alpha = 1.0
                        }
                    }
                    self.pdfListView?.pageSliderView?.alpha = 1.0
                }
            }
        } else if(.signature == functionTypeState) {
            if self.isNavigationBarHidden {
                if !shouldKeepNavBarHidden {
                    self.navigationController?.setNavigationBarHidden(false, animated: true)
                    self.isNavigationBarHidden = false
                }
                UIView.animate(withDuration: 0.3) {
                    if !shouldKeepNavBarHidden {
                        var frame = self.digitalSignatureBar?.frame ?? CGRect.zero
                        frame.origin.y = self.view.bounds.size.height - frame.size.height
                        self.digitalSignatureBar?.frame = frame
                        self.signtureViewController.view?.alpha = 1.0
                        self.searchToolbar?.alpha = 1.0
                    }
                    self.pdfListView?.pageSliderView?.alpha = 1.0
                }
            }
        } else {
            if self.isNavigationBarHidden {
                if !shouldKeepNavBarHidden {
                    self.isNavigationBarHidden = false
                    self.navigationController?.setNavigationBarHidden(false, animated: true)
                }
                UIView.animate(withDuration: 0.3) {
                    self.pdfListView?.pageSliderView?.alpha = 1.0
                    if !shouldKeepNavBarHidden {
                        self.searchToolbar?.alpha = 1.0
                    }
                }
            }
        }
    }
    
    open func PDFListViewPerformAnnotationAdd(_ pdfListView: CPDFListView, forAnnotation annotation: CPDFAnnotation) {
        self.delegate?.PDFViewBaseControllerAnndotationAdded?(self, forAnnotation: annotation)
    }
    
    open func PDFListViewPerformAnnotationSelect(_ pdfListView: CPDFListView, forAnnotation annotation: CPDFAnnotation, isSelected: Bool) {
        self.delegate?.PDFViewBaseControllerAnndotationSelect?(self, forAnnotation: annotation, isSelected: isSelected)
    }
    
    open func PDFListViewPerformFormAdd(_ pdfListView: CPDFListView, forForm form: CPDFWidgetAnnotation) {
        self.delegate?.PDFViewBaseControllerFormFieldAdded?(self, forFormField: form)
    }
    
    open func PDFListViewPerformFormSelect(_ pdfListView: CPDFListView, forForm form: CPDFWidgetAnnotation, isSelected: Bool) {
        self.delegate?.PDFViewBaseControllerFormFieldSelect?(self, forFormField: form, isSelected: isSelected)
    }
    
    
    // MARK: - CPDFCustomMenuReporting
    
    open override func handleCustomMenuAction(fronView view: Any, payload: [String : Any]) {
        self.delegate?.PDFViewBaseControllerHandleCustomMenuAction?(self, fronView: view, payload: payload)
    }
    
    // MARK: - CPDFFormBarDelegate
    
    public func formBarPropertyDialogDismissed(_ formBar: CPDFFormToolBar, forAnnotationMode annotationMode: CPDFViewAnnotationMode) {
        self.delegate?.PDFViewBaseControllerFormPropertyDialogDismissed?(self, forAnnotationMode: annotationMode)
    }
    
    // MARK: - CPDFEditToolBarDelegate
    public func editClick(in toolBar: CPDFEditToolBar, editMode mode: Int) {
        self.editMode = CPDFEditMode(rawValue: UInt(mode)) ?? .text
    }
    
    public func undoDidClick(in toolBar: CPDFEditToolBar) {
        self.pdfListView?.editTextUndo()
    }
    
    public func redoDidClick(in toolBar: CPDFEditToolBar) {
        self.pdfListView?.editTextRedo()
    }
    
    public func propertyEditDidClick(in toolBar: CPDFEditToolBar) {
        self.showMenuList()
    }
    
    // MARK: - CPDFAddReplyViewControllerDelegate
    
    public func addReplyViewController(_ viewController: CPDFAddReplyViewController, WithAnnotation annotation: CPDFAnnotation) {
        let viewReplyViewController = CPDFViewReplyViewController(anntation: annotation)
        viewReplyViewController.delegate = self
        self.navigationController?.pushViewController(viewReplyViewController, animated: false)
    }
    
    // MARK: - CPDFViewReplyViewControllerDelegate
    
    public func viewReplyViewController(_ viewController: CPDFViewReplyViewController, deleteAnnotation annotation: CPDFAnnotation) {
        annotation.page.removeAnnotation(annotation)
        self.pdfListView?.updateActiveAnnotations([])
        self.pdfListView?.setNeedsDisplayFor(annotation.page)
    }
    
    // MARK: - CPDFPageEditViewControllerDelegate
    
    open override func pageEditViewControllerDone(_ pageEditViewController: CPDFPageEditViewController) {
        pageEditViewController.dismiss(animated: false) {
            if(pageEditViewController.isPageEdit) {
                self.pdfListView?.layoutDocumentView()
                self.pdfListView?.reloadInputViews()
                self.selectDocumentRefresh()
                self.pdfListView?.reloadInputViews()
                
                let cout = self.pdfListView?.document.pageCount ?? 0
                if cout == 1 {
                    self.pdfListView?.pageSliderView?.isHidden = true
                } else if cout > 1 {
                    self.pdfListView?.pageSliderView?.isHidden = false
                }
            }
            self.delegate?.PDFViewBaseControllerPageEditBack?(self)
        }
    }
    
    open override func pageEditViewController(_ pageEditViewController: CPDFPageEditViewController, pageIndex: Int, isPageEdit: Bool) {
        pageEditViewController.dismiss(animated: true) {
            if isPageEdit {
                self.pdfListView?.layoutDocumentView()
                self.pdfListView?.reloadInputViews()
                self.pdfListView?.go(toPageIndex: pageIndex, animated: false)
                if self.functionTypeState == .edit {
                    DispatchQueue.main.asyncAfter(deadline: .now() + 0.3) {
                        self.pdfListView?.setNeedsDisplayForVisiblePages()
                    }
                }
                let cout = self.pdfListView?.document.pageCount ?? 0
                if cout == 1 {
                    self.pdfListView?.pageSliderView?.isHidden = true
                } else if cout > 1 {
                    self.pdfListView?.pageSliderView?.isHidden = false
                }
            } else {
                self.pdfListView?.go(toPageIndex: pageIndex, animated: false)
                if self.functionTypeState == .edit {
                    DispatchQueue.main.asyncAfter(deadline: .now() + 0.3) {
                        self.pdfListView?.setNeedsDisplayForVisiblePages()
                    }
                }
            }
        }
    }
    
    // MARK: - CPDFKeyboardToolbarDelegate
    public func keyboardShouldDissmiss(_ toolbar: CPDFKeyboardToolbar) {
        self.pdfListView?.commitEditAnnotationFreeText()
        self.pdfListView?.setAnnotationMode(.CPDFViewAnnotationModenone)
        self.annotationBar?.reloadData()
        self.annotationBar?.updatePropertiesButtonState()
    }
    
    // MARK: - CPDFAnnotationBarDelegate
    public func annotationBarClick(_ annotationBar: CPDFAnnotationToolBar, clickAnnotationMode annotationMode: Int, forSelected isSelected: Bool, forButton button: UIButton) {
        if CPDFViewAnnotationMode(rawValue: annotationMode) == .ink || CPDFViewAnnotationMode(rawValue: annotationMode) == .pencilDrawing || CPDFViewAnnotationMode(rawValue: annotationMode) == .eraser {
            if isSelected {
                if CPDFViewAnnotationMode(rawValue: annotationMode) == .pencilDrawing {
                   enterPecilDrawMode()
                } else {
                   enterInkMode()
                }
                self.signtureViewController.view.isHidden = true
            } else {
                if CPDFViewAnnotationMode(rawValue: annotationMode) == .pencilDrawing {
                    exitPecilDrawMode()
                } else {
                   exitInkMode()
                }
                self.signtureViewController.view.isHidden = false
            }
        } else if CPDFViewAnnotationMode(rawValue: annotationMode) == .sound && !isSelected {
            if self.soundPlayBar?.soundState == .record {
                self.soundPlayBar?.stopRecord()
            } else if self.soundPlayBar?.soundState == .play {
                self.soundPlayBar?.stopAudioPlay()
            }
            
            if pdfListView?.annotationMode == .ink {
                exitInkMode()
            }
        } else {
            if pdfListView?.annotationMode == .ink {
                exitInkMode()
            }
        }
    }
    
    public func annotationBarOpenPicker(_ annotationBar: CPDFAnnotationToolBar, clickAnnotationMode annotationMode: Int) {
        self.delegate?.PDFViewBaseControllerAutoShowAnnotationPicker?(self, forAnnotationMode: CPDFViewAnnotationMode(rawValue: annotationMode) ?? .CPDFViewAnnotationModenone, forAnnotation: nil)
    }
    
    public func annotationBarDialogDismissed(_ annotationBar: CPDFAnnotationToolBar, forAnnotationMode annotationMode: CPDFViewAnnotationMode) {
        self.delegate?.PDFViewBaseControllerAnnotationDialogDismissed?(self, forAnnotationMode: annotationMode)
    }

    public func annotationBarPencilDrawingCompleted(_ annotationBar: CPDFAnnotationToolBar, pageIndex: Int) {
        self.delegate?.PDFViewBaseControllerPencilDrawingCompleted?(self, pageIndex: pageIndex)
    }

    public func annotationBarPencilDrawingDiscarded(_ annotationBar: CPDFAnnotationToolBar, pageIndex: Int) {
        self.delegate?.PDFViewBaseControllerPencilDrawingDiscarded?(self, pageIndex: pageIndex)
    }

    private func exitInkMode() {
        if self.configuration?.navbarDisplayState == .automatic {
            if self.configuration?.mainToolbarVisible == true {
                self.navigationController?.setNavigationBarHidden(false, animated: true)
            }
            
            UIView.animate(withDuration: 0.3) {
                self.pdfListView?.pageSliderView?.alpha = 1.0
                self.searchToolbar?.alpha = 1.0
            }
        }
        
        self.pdfListView?.scrollEnabled = true
        
    }
    
    private func exitPecilDrawMode() {
        if self.configuration?.navbarDisplayState == .automatic {
            if self.configuration?.mainToolbarVisible == true {
                self.navigationController?.setNavigationBarHidden(false, animated: true)
            }
            self.isNavigationBarHidden = false
            UIView.animate(withDuration: 0.3) {
                var frame = self.annotationBar?.frame ?? CGRect.zero
                frame.origin.y = self.view.bounds.size.height - frame.size.height
                self.annotationBar?.frame = frame
                self.pdfListView?.pageSliderView?.alpha = 1.0
                self.searchToolbar?.alpha = 1.0
            }
        }
    }
    
    private func enterInkMode() {
        if self.configuration?.navbarDisplayState == .automatic {
            if self.configuration?.mainToolbarVisible == true {
                self.navigationController?.setNavigationBarHidden(true, animated: true)
            }
            
            UIView.animate(withDuration: 0.3) {
                self.pdfListView?.pageSliderView?.alpha = 0.0
                self.searchToolbar?.alpha = 0.0
            }
        }
    }
    
    private func enterPecilDrawMode() {
        if self.configuration?.navbarDisplayState == .automatic {
            if self.configuration?.mainToolbarVisible == true {
                self.navigationController?.setNavigationBarHidden(true, animated: true)
            }
            self.isNavigationBarHidden = true
            
            UIView.animate(withDuration: 0.3) {
                var frame = self.annotationBar?.frame ?? CGRect.zero
                frame.origin.y = self.view.bounds.size.height
                self.annotationBar?.frame = frame
                self.pdfListView?.pageSliderView?.alpha = 0.0
                self.searchToolbar?.alpha = 0.0
                var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
                inset.bottom = 0
                self.pdfListView?.documentView().contentInset = inset
            }
        }
    }
    
    // MARK: - CPDFNoteOpenViewControllerDelegate
    
    public func getNoteOpenViewController(_ noteOpenVC: CPDFNoteOpenViewController, content: String, isDelete: Bool) {
        if isDelete {
            if noteOpenVC.annotation is CPDFTextAnnotation &&  noteOpenVC.annotation?.page != nil {
                noteOpenVC.annotation?.page?.removeAnnotation(noteOpenVC.annotation)
                self.pdfListView?.setNeedsDisplayFor(noteOpenVC.annotation?.page)
                if self.pdfListView?.activeAnnotations?.contains(noteOpenVC.annotation ?? CPDFAnnotation()) == true {
                    var activeAnnotations:[CPDFAnnotation] = self.pdfListView?.activeAnnotations ?? []
                    if let index = activeAnnotations.firstIndex(of: noteOpenVC.annotation ?? CPDFAnnotation()) {
                        activeAnnotations.remove(at: index)
                        self.pdfListView?.updateActiveAnnotations(activeAnnotations)
                    }
                }
            } else if noteOpenVC.annotation?.cpdf_canEditContents != false {
                // For non-note annotations "delete" clears the note text, which locked contents forbid.
                noteOpenVC.annotation?.contents = ""
            }
            
        } else {
            if let markupAnnotation = noteOpenVC.annotation as? CPDFMarkupAnnotation {
                markupAnnotation.contents = content
            } else if let textAnnotation = noteOpenVC.annotation as? CPDFTextAnnotation {
                if !content.isEmpty {
                    textAnnotation.contents = content
                } else {
                    if self.pdfListView?.activeAnnotations?.contains(noteOpenVC.annotation ?? CPDFAnnotation()) == true {
                        self.pdfListView?.updateActiveAnnotations([])
                    }
                    
                    if noteOpenVC.annotation?.page != nil {
                        noteOpenVC.annotation?.page?.removeAnnotation(noteOpenVC.annotation ?? CPDFAnnotation())
                        self.pdfListView?.setNeedsDisplayFor(noteOpenVC.annotation?.page)
                    }
                }
            } else {
                noteOpenVC.annotation?.contents = content
            }
        }
    }
    
    // MARK: - CPDFNoteOpenViewControllerDelegate
    public func soundPlayBarRecordFinished(_ soundPlayBar: CPDFSoundPlayBar, withFile filePath: String) {
        guard let page = self.pdfListView?.document.page(at: UInt(CPDFMediaManager.sharedManager.pageNum)) else {
            return
        }
        let annotation:CPDFSoundAnnotation = CPDFSoundAnnotation(page: page, document: self.pdfListView?.document) ?? CPDFSoundAnnotation()
        if ((annotation.setMediaPath(filePath))) {
            var bounds:CGRect = annotation.bounds
            let ptinPoint:CGPoint = CPDFMediaManager.sharedManager.ptInPdf
            
            bounds.origin.x = ptinPoint.x - bounds.size.width / 2.0
            bounds.origin.y = ptinPoint.y - bounds.size.height / 2.0
            annotation.bounds = bounds
            self.pdfListView?.addAnnotation(annotation, for: page)
        }
        CPDFMediaManager.sharedManager.mediaState = .stop
        self.pdfListView?.stopRecord()
    }
    
    public func soundPlayBarRecordCancel(_ soundPlayBar: CPDFSoundPlayBar) {
        if self.soundPlayBar?.soundState == .record {
            self.pdfListView?.stopRecord()
        }
        CPDFMediaManager.sharedManager.mediaState = .stop
    }
    
    public func soundPlayBarPlayClose(_ soundPlayBar: CPDFSoundPlayBar) {
        CPDFMediaManager.sharedManager.mediaState = .stop
    }
    
    // MARK: - Notification
    
    @objc func signatureHaveChangeDidChangeNotification(_ notification: Notification) {
        if pdfListView === notification.object as? CPDFListView {
            if let signatures = pdfListView?.document.signatures() {
                var mSignatures = [CPDFSignature]()
                for sign in signatures {
                    if sign.signers.count > 0 {
                        mSignatures.append(sign)
                    }
                }
                self.signatures = mSignatures
            }
        }
        
        if self.digitalSignatureBar?.superview != nil {
            self.digitalSignatureBar?.updateStatusWith(signatures: self.signatures)
        }
        
        if self.signtureViewController.view.superview != nil {
            verifySignature()
        }
        
    }
    
    @objc func signatureTrustCerDidChangeNotification(_ notification: Notification) {
        let signatures = pdfListView?.document.signatures()
        if let signatures = pdfListView?.document.signatures() {
            var mSignatures = [CPDFSignature]()
            for sign in signatures {
                if sign.signers.count > 0 {
                    mSignatures.append(sign)
                }
            }
            self.signatures = mSignatures
        }
        
        if self.digitalSignatureBar?.superview != nil {
            self.digitalSignatureBar?.updateStatusWith(signatures: self.signatures)
        }
        
        if self.signtureViewController.view.superview != nil {
            verifySignature()
        }
        if let signtureVerifyViewController = self.signtureVerifyViewController {
            signtureVerifyViewController.signatures = signatures ?? []
            signtureVerifyViewController.PDFListView = pdfListView
            signtureVerifyViewController.reloadData()
        }
    }
    
    @objc func PDFPageDidRemoveAnnotationNotification(notification :NSNotification) {
        if let annotation = notification.object as? CPDFAnnotation, annotation is CPDFSoundAnnotation { self.soundPlayBar?.stopAudioPlay()
            if ((self.soundPlayBar?.isDescendant(of: self.view)) != nil) {
                self.soundPlayBar?.removeFromSuperview()
            }
        } else if let annotation = notification.object as? CPDFAnnotation,
                  let signatureWidgetAnnotation = annotation as? CPDFSignatureWidgetAnnotation,
                  let signature = signatureWidgetAnnotation.signature(),
                  let page = annotation.page {
            
            pdfListView?.document.removeSignature(signature)
            
            annotation.updateAppearanceStream()
            pdfListView?.setNeedsDisplayFor(page)
            
            NotificationCenter.default.post(name: Notification.Name(CSignatureHaveChangeDidChangeNotification.rawValue), object: pdfListView)
        }
    }

    // MARK: - CPDFToolsViewControllerDelegate
    
    public func CPDFToolsViewControllerDismiss(_ viewController: CPDFToolsViewController, selectItemAtIndex selectIndex: CPDFToolFunctionTypeState) {
        if selectIndex == .viewer {
            self.enterViewerMode()
        } else if selectIndex == .edit {
            self.enterEditMode()
        } else if selectIndex == .annotation {
            self.enterAnnotationMode()
        } else if selectIndex == .form {
            self.formBar?.updateStatus()
            self.enterFormMode()
        } else if selectIndex == .signature {
            self.enterSignatureMode()
        }
        self.pdfListView?.setNeedsLayout()
        self.pdfListView?.pageSliderView?.reloadData()

    }
    
    // MARK: - CPDFBOTAViewControllerDelegate
    
    open override func botaViewControllerDismiss(_ botaViewController: CPDFBOTAViewController) {
        // 修复 present BOTA 后 pop 回来导航栏显示的问题
        if let configuration = self.configuration, configuration.navbarDisplayState == .never || configuration.mainToolbarVisible == false {
            self.navigationController?.setNavigationBarHidden(true, animated: false)
        }
    }
    
    // MARK: - CPDFSignatureViewControllerDelegate
    
    public func signatureViewControllerDismiss(_ signatureViewController: CPDFSignatureViewController) {
        self.signatureAnnotation = nil;
        self.delegate?.PDFViewBaseControllerAnnotationDialogDismissed?(self, forAnnotationMode: .signature)
    }
    
    public func signatureViewController(_ signatureViewController: CPDFSignatureViewController, image: UIImage) {
        if (self.signatureAnnotation != nil) {
            self.signatureAnnotation?.sign(with: image)
            self.pdfListView?.setNeedsDisplayFor(self.signatureAnnotation?.page)
            self.signatureAnnotation = nil;
        }
    }
    
    // MARK: - imagePickerDelegate
    
    public func imagePickerController(_ picker: UIImagePickerController, didFinishPickingMediaWithInfo info: [UIImagePickerController.InfoKey : Any]) {
        // The picker can report the same pick more than once; only handle the first report,
        // otherwise the image is inserted twice.
        guard picker.delegate === self else {
            return
        }
        picker.delegate = nil

        var url: URL? = nil
        if #available(iOS 11.0, *) {
            url = info[UIImagePickerController.InfoKey.imageURL] as? URL
        } else {
            url = info[UIImagePickerController.InfoKey.mediaURL] as? URL
        }
        insertPickedImage(url: url, page: addImagePage, target: addImageRect)
        
        picker.dismiss(animated: true, completion: nil)
    }

    /// Inserts the image file at `url` at the position saved by `pdfViewEditingAddImageArea`.
    private func insertPickedImage(url: URL?, page: CPDFPage?, target: CGRect) {
        var image: UIImage? = nil
        if let urlPath = url?.path {
            image = UIImage(contentsOfFile: urlPath)
        }
        
        var img_width: CGFloat = 0
        var img_height: CGFloat = 0
        var scaled_width: CGFloat = 149
        var scaled_height: CGFloat = 210
        
        if let orientation = image?.imageOrientation, orientation != .up, let originalImage = image {
            // UIGraphicsImageRenderer replacement for UIGraphicsBeginImageContext(size):
            // scale 1.0, non-opaque, standard (8-bit sRGB) range; no image for an empty size.
            if originalImage.size.width > 0, originalImage.size.height > 0 {
                let format = UIGraphicsImageRendererFormat()
                format.scale = 1.0
                format.opaque = false
                format.preferredRange = .standard
                image = UIGraphicsImageRenderer(size: originalImage.size, format: format).image { _ in
                    originalImage.draw(in: CGRect(x: 0, y: 0, width: originalImage.size.width, height: originalImage.size.height))
                }
            } else {
                image = nil
            }
            
            img_width = image?.size.width ?? 0
            img_height = image?.size.height ?? 0
        } else {
            img_width = image?.size.width ?? 0
            img_height = image?.size.height ?? 0
        }
        
        let scaled = min(scaled_width / img_width, scaled_height / img_height)
        scaled_height = img_height * scaled
        scaled_width = img_width * scaled
        
        let rect = CGRect(x: target.origin.x, y: target.origin.y - scaled_height, width: scaled_width, height: scaled_height)
        self.pdfListView?.createEmptyImage(rect, page: page, path: url?.path)
    }
    
    // MARK: - UIDocumentPickerDelegate
    
    open override func documentPicker(_ controller: UIDocumentPickerViewController, didPickDocumentsAt urls: [URL]) {
        if pkcs12DocumentPickerViewController == controller {
            if let fileUrl = urls.first, fileUrl.startAccessingSecurityScopedResource() {
                let fileCoordinator = NSFileCoordinator()
                var error: NSError?
                
                fileCoordinator.coordinate(readingItemAt: fileUrl, options: [], error: &error) { newURL in
                    let documentFolder = NSHomeDirectory() + "/Documents/Files"
                    
                    if !FileManager.default.fileExists(atPath: documentFolder) {
                        try? FileManager.default.createDirectory(at: URL(fileURLWithPath: documentFolder), withIntermediateDirectories: true, attributes: nil)
                    }
                    
                    let documentPath = documentFolder + "/" + newURL.lastPathComponent
                    
                    if !FileManager.default.fileExists(atPath: documentPath) {
                        try? FileManager.default.copyItem(at: newURL, to: URL(fileURLWithPath: documentPath))
                    }
                    
                    let url = URL(fileURLWithPath: documentPath)
                    let certificateViewController = CImportCertificateViewController(p12FilePath: url, annotation: self.signatureAnnotation ?? CPDFSignatureWidgetAnnotation())
                    certificateViewController.delegate = self
                    UIApplication.presentedViewController()?.present(certificateViewController, animated: true, completion: nil)
                }
                
                fileUrl.stopAccessingSecurityScopedResource()
            }
        } else if documentPickerViewController == controller {
            let fileUrlAuthozied = urls.first?.startAccessingSecurityScopedResource() ?? false
            if fileUrlAuthozied {
                if self.pdfListView!.isEditing() == true {
                    DispatchQueue.global(qos: .default).async {
                        if self.pdfListView?.isEdited() == true {
                            self.pdfListView?.commitEditing()
                        }
                        DispatchQueue.main.async {
                            self.pdfListView?.endOfEditing()
                            DispatchQueue.global(qos: .default).async {
                                if self.pdfListView?.document.isModified() == true {
                                    let userDefaults = UserDefaults.standard
                                    let isSaveFontSubset = userDefaults.bool(forKey: CPDFSaveFontSubesetKey)
                                    self.pdfListView?.document.write(to: self.pdfListView!.document.documentURL, isSaveFontSubset: isSaveFontSubset)
                                }
                                DispatchQueue.main.async {
                                    self.openFile(with: urls)
                                    
                                    if self.signtureViewController.view.superview != nil {
                                        self.signtureViewController.view.removeFromSuperview()
                                    }
                                    
                                }
                            }
                        }
                    }
                } else {
                    DispatchQueue.global(qos: .default).async {
                        if self.pdfListView?.document.isModified() == true {
                            let userDefaults = UserDefaults.standard
                            let isSaveFontSubset = userDefaults.bool(forKey: CPDFSaveFontSubesetKey)
                            self.pdfListView?.document.write(to: self.pdfListView!.document.documentURL, isSaveFontSubset: isSaveFontSubset)
                        }
                        DispatchQueue.main.async {
                            self.openFile(with: urls)
                            
                            if self.signtureViewController.view.superview != nil {
                                self.signtureViewController.view.removeFromSuperview()
                            }
                        }
                    }
                }
            }
        }
    }
    
    // MARK: - CDigitalTypeSelectViewDelegate
    
    @objc public func CDigitalTypeSelectViewUse(_ digitalTypeSelectView: CDigitalTypeSelectView) {
        DispatchQueue.global(qos: .default).async {
            DispatchQueue.main.async {
                let documentTypes: [UTType] = [.pkcs12]
                self.pkcs12DocumentPickerViewController = UIDocumentPickerViewController(forOpeningContentTypes: documentTypes, asCopy: false)
                self.pkcs12DocumentPickerViewController?.delegate = self
                if self.pkcs12DocumentPickerViewController != nil {
                    UIApplication.presentedViewController()?.present(self.pkcs12DocumentPickerViewController!, animated: true, completion: nil)
                }
            }
        }
    }
    
    @objc public func CDigitalTypeSelectViewCreate(_ digitalTypeSelectView: CDigitalTypeSelectView) {
        let createCertificateViewController = CCreateCertificateInfoViewController(annotation: signatureAnnotation ?? CPDFSignatureWidgetAnnotation())
        createCertificateViewController.delegate = self
        UIApplication.presentedViewController()?.present(createCertificateViewController, animated: true)
    }
    
    // MARK: - CImportCertificateViewControllerDelegate
    
    public func importCertificateViewControllerSave(_ importCertificateViewController: CImportCertificateViewController, PKCS12Cert path: String, password: String, config: CPDFSignatureConfig) {
        importCertificateViewController.dismiss(animated: true) {
            self.writeSignatureToWidget(self.signatureAnnotation ?? CPDFSignatureWidgetAnnotation(), PKCS12Cert: path, password: password, config: config, lockDocument: true)
            self.delegate?.PDFViewBaseControllerDigitalSignatureDone?(self)
        }
    }
    
    public func importCertificateViewControllerCancel(_ importCertificateViewController: CImportCertificateViewController) {
        self.signatureAnnotation?.reset()
        self.signatureAnnotation?.updateAppearanceStream()
        self.dismiss(animated: false)
        pdfListView?.setNeedsDisplayFor(self.signatureAnnotation?.page)
        
        let signatureTypeSelectView = CSignatureTypeSelectView(frame: view.frame, height: 216.0)
        signatureTypeSelectView.autoresizingMask = [.flexibleWidth, .flexibleHeight]
        signatureTypeSelectView.delegate = self
        signatureTypeSelectView.showinView(view)
    }
    
    // MARK: - CCreateCertificateInfoViewControllerDelegate
    
    public func createCertificateInfoViewControllerCancel(_ createCertificateInfoViewController: CCreateCertificateInfoViewController) {
        self.signatureAnnotation?.reset()
        self.signatureAnnotation?.updateAppearanceStream()
        self.dismiss(animated: false)
        pdfListView?.setNeedsDisplayFor(self.signatureAnnotation?.page)
        
        let signatureTypeSelectView = CSignatureTypeSelectView(frame: view.frame, height: 216.0)
        signatureTypeSelectView.autoresizingMask = [.flexibleWidth, .flexibleHeight]
        signatureTypeSelectView.delegate = self
        signatureTypeSelectView.showinView(view)
    }
    
    public func createCertificateInfoViewControllerSave(_ createCertificateInfoViewController: CCreateCertificateInfoViewController, PKCS12Cert path: String, password: String, config: CPDFSignatureConfig) {
        createCertificateInfoViewController.dismiss(animated: true) {
            self.pdfListView?.setNeedsDisplayFor(self.signatureAnnotation?.page)
            self.writeSignatureToWidget(self.signatureAnnotation ?? CPDFSignatureWidgetAnnotation(), PKCS12Cert: path, password: password, config: config, lockDocument: true)
            self.delegate?.PDFViewBaseControllerDigitalSignatureDone?(self)
        }
    }
    
    public func verifySignature() {
        let signatures = self.signatures ?? []
        
        if signatures.count > 0 {
            self.navigationController?.view.isUserInteractionEnabled = false
            
            DispatchQueue.global(qos: .default).async {
                for sign in signatures {
                    sign.verifySignature(with: self.pdfListView?.document)
                }
                
                DispatchQueue.main.async {
                    self.navigationController?.view.isUserInteractionEnabled = true
                    let blockSelf = self
                    
                    self.signtureViewController.updateCertState(signatures)
                    self.signtureViewController.callback = {
                        let signtureVerifyViewController = CPDFSigntureVerifyViewController()
                        signtureVerifyViewController.delegate = blockSelf
                        signtureVerifyViewController.signatures = signatures
                        signtureVerifyViewController.PDFListView = blockSelf.pdfListView
                        let nav = CNavigationController(rootViewController: signtureVerifyViewController)
                        UIApplication.presentedViewController()?.present(nav, animated: true, completion: nil)
                    }
                    
                    if self.signtureViewController.view.superview == nil {
                        self.view.addSubview(self.signtureViewController.view ?? UIView())
                        self.view.bringSubviewToFront(self.signtureViewController.view ?? UIView())
                    }
                    let height = self.navigationController?.navigationBar.frame.maxY ?? 0
                    self.signtureViewController.view.frame = CGRect(x: 0, y: height, width: self.view.frame.size.width, height: 44.0)
                    var tPosY: CGFloat = 0
                    if self.signtureViewController.view.superview != nil {
                        tPosY = self.signtureViewController.view.frame.size.height
                    }
                    
                    if .vertical == CPDFKitConfig.sharedInstance().displayDirection() {
                        var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
                        inset.top += tPosY
                        self.pdfListView?.documentView().contentInset = inset
                    } else {
                        let inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
                        self.pdfListView?.documentView().contentInset = inset
                    }
                }
            }
        } else {
            if self.signtureViewController.view.superview != nil {
                self.signtureViewController.view.removeFromSuperview()
            }
        }
    }
    
    public func hideVerifySignatureView() {
        if self.signtureViewController.view.superview != nil {
            let tPosY = self.signtureViewController.view.frame.size.height
            
            if .vertical == CPDFKitConfig.sharedInstance().displayDirection() {
                var inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
                inset.top -= tPosY
                self.pdfListView?.documentView().contentInset = inset
            } else {
                let inset:UIEdgeInsets = self.pdfListView?.documentView().contentInset ?? UIEdgeInsets.zero
                self.pdfListView?.documentView().contentInset = inset
            }
            
            self.signtureViewController.view.removeFromSuperview()
        }
    }
    
    // MARK: - CPDFSignatureViewControllerDelegate
    
    public func verifySignatureBar(_ pdfSignatureBar: CPDFDigitalSignatureToolBar, sourceButton: UIButton) {
        verifySignature()
    }
    
    public func addSignatureBar(_ pdfSignatureBar: CPDFDigitalSignatureToolBar, sourceButton: UIButton) {
        self.isSelctSignature = sourceButton.isSelected
        
        if self.isSelctSignature {
            pdfListView?.setToolModel(.form)
            pdfListView?.setAnnotationMode(.formModeSign)
        } else {
            pdfListView?.setToolModel(.viewer)
        }
    }
    
    // MARK: - CSignatureTypeSelectViewDelegate
    
    public func signatureTypeSelectViewElectronic(_ signatureTypeSelectView: CSignatureTypeSelectView) {
        let signatureVC = CPDFSignatureViewController(style:nil)
        let presentationController = AAPLCustomPresentationController(presentedViewController: signatureVC, presenting: self)
        signatureVC.delegate = self
        signatureVC.transitioningDelegate = presentationController
        UIApplication.presentedViewController()?.present(signatureVC, animated: true, completion: nil)
    }
    
    public func signatureTypeSelectViewDigital(_ signatureTypeSelectView: CSignatureTypeSelectView) {
        let digitalTypeSelect = CDigitalTypeSelectView.loadFromNib()
        digitalTypeSelect.delegate = self
        digitalTypeSelect.frame = view.frame
        digitalTypeSelect.show(in: view)
    }
    
}
