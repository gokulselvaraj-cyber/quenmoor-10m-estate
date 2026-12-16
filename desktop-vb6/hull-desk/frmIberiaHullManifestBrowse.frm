VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmIberiaHullManifestBrowse 
   Caption         =   "Iberia Hull Manifest"
   ClientHeight    =   5040
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmIberiaHullManifestBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   5040
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblManifestNo 
      Caption         =   "Manifest no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtManifestNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   2400
   End
   Begin VB.Label lblHullRef 
      Caption         =   "Hull ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtHullRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   2400
   End
   Begin VB.Label lblApprovedFlag 
      Caption         =   "Approved flag:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.CheckBox chkApprovedFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   2400
   End
   Begin VB.Label lblTaxAmount 
      Caption         =   "Tax amount:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtTaxAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   1800
   End
   Begin VB.Label lblStatusCode 
      Caption         =   "Status code:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.ComboBox cboStatusCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   1800
   End
   Begin VB.Label lblEffectiveDate 
      Caption         =   "Effective date:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox dtpEffectiveDate 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   1800
   End
   Begin VB.Label lblCreatedBy 
      Caption         =   "Created by:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtCreatedBy 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   2400
   End
   Begin VB.Label lblCargoClass 
      Caption         =   "Cargo class:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.ComboBox cboCargoClass 
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3600
      Width           =   3600
   End
   Begin VB.CommandButton cmdSave 
      Caption         =   "&Save"
      Height          =   375
      Left            =   4200
      TabIndex        =   8
      Top             =   4080
      Width           =   1215
   End
   Begin VB.CommandButton cmdCancel 
      Caption         =   "&Cancel"
      Height          =   375
      Left            =   5500
      TabIndex        =   9
      Top             =   4080
      Width           =   1215
   End
End
Attribute VB_Name = "frmIberiaHullManifestBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_ManifestNo As String
Private m_HullRef As String
Private m_ApprovedFlag As String
Private m_TaxAmount As String
Private m_StatusCode As String
Private m_EffectiveDate As String
Private m_CreatedBy As String
Private m_CargoClass As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine enriches iberia hull manifest when the surveyor report arrives
' Changed: 2023-04-05 RKM
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Iberia Hull Manifest - " & modSession.CurrentUser
    FillCodeList cboStatusCode, "STATUS_CODE"
    FillCodeList cboCargoClass, "CARGO_CLASS"
    m_Dirty = False
    Exit Sub
ErrHandler:
    LogError "Form_Load", Err.Number, Err.Description
End Sub

Private Sub cmdSave_Click()
    If Not ValidateAll() Then Exit Sub
    If SaveRecord() Then
        m_Dirty = False
        Unload Me
    End If
End Sub

Private Sub cmdCancel_Click()
    If m_Dirty Then
        If MsgBox("Discard changes?", vbYesNo + vbQuestion, App.Title) = vbNo Then Exit Sub
    End If
    Unload Me
End Sub

Private Function ValidateAll() As Boolean
    ValidateAll = False
    If Not ValidateManifestNo() Then Exit Function
    If Not ValidateHullRef() Then Exit Function
    If Not ValidateApprovedFlag() Then Exit Function
    If Not ValidateTaxAmount() Then Exit Function
    If Not ValidateStatusCode() Then Exit Function
    If Not ValidateEffectiveDate() Then Exit Function
    If Not ValidateCreatedBy() Then Exit Function
    If Not ValidateCargoClass() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE IBERIA_HULL_MANIFEST SET HULL_REF = '" & Replace(txtHullRef.Text, "'", "''") & "' WHERE MANIFEST_NO = '" & m_ManifestNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtManifestNo_Change()
    m_Dirty = True
End Sub

Private Sub txtHullRef_Change()
    m_Dirty = True
End Sub

Private Sub chkApprovedFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtTaxAmount_Change()
    m_Dirty = True
End Sub

Private Sub cboStatusCode_Change()
    m_Dirty = True
End Sub

Private Sub dtpEffectiveDate_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedBy_Change()
    m_Dirty = True
End Sub

Private Sub cboCargoClass_Change()
    m_Dirty = True
End Sub

Private Function ValidateManifestNo() As Boolean
    On Error GoTo ErrHandler
    ValidateManifestNo = False
    If Len(Trim$(txtManifestNo.Text)) = 0 Then
        MsgBox "Manifest no is required.", vbExclamation, App.Title
        txtManifestNo.SetFocus
        Exit Function
    End If
    If Len(txtManifestNo.Text) > 12 Then
        MsgBox "Manifest no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateManifestNo = True
    Exit Function
ErrHandler:
    LogError "ValidateManifestNo", Err.Number, Err.Description
    ValidateManifestNo = False
End Function

Private Function ValidateHullRef() As Boolean
    On Error GoTo ErrHandler
    ValidateHullRef = False
    If Len(Trim$(txtHullRef.Text)) = 0 Then
        MsgBox "Hull ref is required.", vbExclamation, App.Title
        txtHullRef.SetFocus
        Exit Function
    End If
    If Len(txtHullRef.Text) > 16 Then
        MsgBox "Hull ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateHullRef = True
    Exit Function
ErrHandler:
    LogError "ValidateHullRef", Err.Number, Err.Description
    ValidateHullRef = False
End Function

Private Function ValidateApprovedFlag() As Boolean
    On Error GoTo ErrHandler
    ValidateApprovedFlag = False
    ' flag fields need no validation
    ValidateApprovedFlag = True
    Exit Function
ErrHandler:
    LogError "ValidateApprovedFlag", Err.Number, Err.Description
    ValidateApprovedFlag = False
End Function

Private Function ValidateTaxAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateTaxAmount = False
    If Not IsNumeric(txtTaxAmount.Text) Then
        MsgBox "Tax amount must be a number.", vbExclamation
        txtTaxAmount.SetFocus
        Exit Function
    End If
    If CCur(txtTaxAmount.Text) < 0 Or CCur(txtTaxAmount.Text) > 99999 Then
        MsgBox "Tax amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateTaxAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateTaxAmount", Err.Number, Err.Description
    ValidateTaxAmount = False
End Function

Private Function ValidateStatusCode() As Boolean
    On Error GoTo ErrHandler
    ValidateStatusCode = False
    If Len(Trim$(cboStatusCode.Text)) = 0 Then
        MsgBox "Status code is required.", vbExclamation, App.Title
        cboStatusCode.SetFocus
        Exit Function
    End If
    If Len(cboStatusCode.Text) > 3 Then
        MsgBox "Status code may not exceed 3 characters.", vbExclamation
        Exit Function
    End If
    ValidateStatusCode = True
    Exit Function
ErrHandler:
    LogError "ValidateStatusCode", Err.Number, Err.Description
    ValidateStatusCode = False
End Function

Private Function ValidateEffectiveDate() As Boolean
    On Error GoTo ErrHandler
    ValidateEffectiveDate = False
    If Not IsDate(dtpEffectiveDate.Text) Then
        MsgBox "Enter a valid date for effective date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpEffectiveDate.Text) < DateSerial(1991, 1, 1) Then
        MsgBox "Effective date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateEffectiveDate = True
    Exit Function
ErrHandler:
    LogError "ValidateEffectiveDate", Err.Number, Err.Description
    ValidateEffectiveDate = False
End Function

Private Function ValidateCreatedBy() As Boolean
    On Error GoTo ErrHandler
    ValidateCreatedBy = False
    If Len(Trim$(txtCreatedBy.Text)) = 0 Then
        MsgBox "Created by is required.", vbExclamation, App.Title
        txtCreatedBy.SetFocus
        Exit Function
    End If
    If Len(txtCreatedBy.Text) > 12 Then
        MsgBox "Created by may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateCreatedBy = True
    Exit Function
ErrHandler:
    LogError "ValidateCreatedBy", Err.Number, Err.Description
    ValidateCreatedBy = False
End Function

Private Function ValidateCargoClass() As Boolean
    On Error GoTo ErrHandler
    ValidateCargoClass = False
    If Len(Trim$(cboCargoClass.Text)) = 0 Then
        MsgBox "Cargo class is required.", vbExclamation, App.Title
        cboCargoClass.SetFocus
        Exit Function
    End If
    If Len(cboCargoClass.Text) > 4 Then
        MsgBox "Cargo class may not exceed 4 characters.", vbExclamation
        Exit Function
    End If
    ValidateCargoClass = True
    Exit Function
ErrHandler:
    LogError "ValidateCargoClass", Err.Number, Err.Description
    ValidateCargoClass = False
End Function

