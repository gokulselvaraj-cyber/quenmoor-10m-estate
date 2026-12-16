VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmIberiaStorageManifestBrowse 
   Caption         =   "Iberia Storage Manifest"
   ClientHeight    =   6000
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmIberiaStorageManifestBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   6000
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
   Begin VB.Label lblStorageRef 
      Caption         =   "Storage ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtStorageRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   1800
   End
   Begin VB.Label lblCreatedTs 
      Caption         =   "Created ts:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtCreatedTs 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   1800
   End
   Begin VB.Label lblInsuredName 
      Caption         =   "Insured name:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtInsuredName 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   3600
   End
   Begin VB.Label lblCurrencyCode 
      Caption         =   "Currency code:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.ComboBox cboCurrencyCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   2400
   End
   Begin VB.Label lblUpdatedTs 
      Caption         =   "Updated ts:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtUpdatedTs 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   2400
   End
   Begin VB.Label lblVesselName 
      Caption         =   "Vessel name:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtVesselName 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   1800
   End
   Begin VB.Label lblSumInsured 
      Caption         =   "Sum insured:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.TextBox txtSumInsured 
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3600
      Width           =   3600
   End
   Begin VB.Label lblTaxAmount 
      Caption         =   "Tax amount:"
      Height          =   255
      Left            =   240
      Top             =   4080
      Width           =   1815
   End
   Begin VB.TextBox txtTaxAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   8
      Top             =   4080
      Width           =   2400
   End
   Begin VB.Label lblApprovedFlag 
      Caption         =   "Approved flag:"
      Height          =   255
      Left            =   240
      Top             =   4560
      Width           =   1815
   End
   Begin VB.CheckBox chkApprovedFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   9
      Top             =   4560
      Width           =   1800
   End
   Begin VB.CommandButton cmdSave 
      Caption         =   "&Save"
      Height          =   375
      Left            =   4200
      TabIndex        =   10
      Top             =   5040
      Width           =   1215
   End
   Begin VB.CommandButton cmdCancel 
      Caption         =   "&Cancel"
      Height          =   375
      Left            =   5500
      TabIndex        =   11
      Top             =   5040
      Width           =   1215
   End
End
Attribute VB_Name = "frmIberiaStorageManifestBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_ManifestNo As String
Private m_StorageRef As String
Private m_CreatedTs As String
Private m_InsuredName As String
Private m_CurrencyCode As String
Private m_UpdatedTs As String
Private m_VesselName As String
Private m_SumInsured As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine archives iberia storage manifest for the nightly close
' Changed: 2020-01-02 HLP
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Iberia Storage Manifest - " & modSession.CurrentUser
    FillCodeList cboCurrencyCode, "CURRENCY_CODE"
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
    If Not ValidateStorageRef() Then Exit Function
    If Not ValidateCreatedTs() Then Exit Function
    If Not ValidateInsuredName() Then Exit Function
    If Not ValidateCurrencyCode() Then Exit Function
    If Not ValidateUpdatedTs() Then Exit Function
    If Not ValidateVesselName() Then Exit Function
    If Not ValidateSumInsured() Then Exit Function
    If Not ValidateTaxAmount() Then Exit Function
    If Not ValidateApprovedFlag() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE IBERIA_STORAGE_MANIFEST SET STORAGE_REF = '" & Replace(txtStorageRef.Text, "'", "''") & "' WHERE MANIFEST_NO = '" & m_ManifestNo & "'"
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

Private Sub txtStorageRef_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedTs_Change()
    m_Dirty = True
End Sub

Private Sub txtInsuredName_Change()
    m_Dirty = True
End Sub

Private Sub cboCurrencyCode_Change()
    m_Dirty = True
End Sub

Private Sub txtUpdatedTs_Change()
    m_Dirty = True
End Sub

Private Sub txtVesselName_Change()
    m_Dirty = True
End Sub

Private Sub txtSumInsured_Change()
    m_Dirty = True
End Sub

Private Sub txtTaxAmount_Change()
    m_Dirty = True
End Sub

Private Sub chkApprovedFlag_Change()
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

Private Function ValidateStorageRef() As Boolean
    On Error GoTo ErrHandler
    ValidateStorageRef = False
    If Len(Trim$(txtStorageRef.Text)) = 0 Then
        MsgBox "Storage ref is required.", vbExclamation, App.Title
        txtStorageRef.SetFocus
        Exit Function
    End If
    If Len(txtStorageRef.Text) > 10 Then
        MsgBox "Storage ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateStorageRef = True
    Exit Function
ErrHandler:
    LogError "ValidateStorageRef", Err.Number, Err.Description
    ValidateStorageRef = False
End Function

Private Function ValidateCreatedTs() As Boolean
    On Error GoTo ErrHandler
    ValidateCreatedTs = False
    If Not IsDate(txtCreatedTs.Text) Then
        MsgBox "Enter a valid date for created ts.", vbExclamation
        Exit Function
    End If
    If CDate(txtCreatedTs.Text) < DateSerial(1998, 1, 1) Then
        MsgBox "Created ts is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateCreatedTs = True
    Exit Function
ErrHandler:
    LogError "ValidateCreatedTs", Err.Number, Err.Description
    ValidateCreatedTs = False
End Function

Private Function ValidateInsuredName() As Boolean
    On Error GoTo ErrHandler
    ValidateInsuredName = False
    If Len(Trim$(txtInsuredName.Text)) = 0 Then
        MsgBox "Insured name is required.", vbExclamation, App.Title
        txtInsuredName.SetFocus
        Exit Function
    End If
    If Len(txtInsuredName.Text) > 60 Then
        MsgBox "Insured name may not exceed 60 characters.", vbExclamation
        Exit Function
    End If
    ValidateInsuredName = True
    Exit Function
ErrHandler:
    LogError "ValidateInsuredName", Err.Number, Err.Description
    ValidateInsuredName = False
End Function

Private Function ValidateCurrencyCode() As Boolean
    On Error GoTo ErrHandler
    ValidateCurrencyCode = False
    If Len(Trim$(cboCurrencyCode.Text)) = 0 Then
        MsgBox "Currency code is required.", vbExclamation, App.Title
        cboCurrencyCode.SetFocus
        Exit Function
    End If
    If Len(cboCurrencyCode.Text) > 3 Then
        MsgBox "Currency code may not exceed 3 characters.", vbExclamation
        Exit Function
    End If
    ValidateCurrencyCode = True
    Exit Function
ErrHandler:
    LogError "ValidateCurrencyCode", Err.Number, Err.Description
    ValidateCurrencyCode = False
End Function

Private Function ValidateUpdatedTs() As Boolean
    On Error GoTo ErrHandler
    ValidateUpdatedTs = False
    If Not IsDate(txtUpdatedTs.Text) Then
        MsgBox "Enter a valid date for updated ts.", vbExclamation
        Exit Function
    End If
    If CDate(txtUpdatedTs.Text) < DateSerial(1998, 1, 1) Then
        MsgBox "Updated ts is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateUpdatedTs = True
    Exit Function
ErrHandler:
    LogError "ValidateUpdatedTs", Err.Number, Err.Description
    ValidateUpdatedTs = False
End Function

Private Function ValidateVesselName() As Boolean
    On Error GoTo ErrHandler
    ValidateVesselName = False
    If Len(Trim$(txtVesselName.Text)) = 0 Then
        MsgBox "Vessel name is required.", vbExclamation, App.Title
        txtVesselName.SetFocus
        Exit Function
    End If
    If Len(txtVesselName.Text) > 40 Then
        MsgBox "Vessel name may not exceed 40 characters.", vbExclamation
        Exit Function
    End If
    ValidateVesselName = True
    Exit Function
ErrHandler:
    LogError "ValidateVesselName", Err.Number, Err.Description
    ValidateVesselName = False
End Function

Private Function ValidateSumInsured() As Boolean
    On Error GoTo ErrHandler
    ValidateSumInsured = False
    If Not IsNumeric(txtSumInsured.Text) Then
        MsgBox "Sum insured must be a number.", vbExclamation
        txtSumInsured.SetFocus
        Exit Function
    End If
    If CCur(txtSumInsured.Text) < 0 Or CCur(txtSumInsured.Text) > 50000000 Then
        MsgBox "Sum insured is out of range.", vbExclamation
        Exit Function
    End If
    ValidateSumInsured = True
    Exit Function
ErrHandler:
    LogError "ValidateSumInsured", Err.Number, Err.Description
    ValidateSumInsured = False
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

