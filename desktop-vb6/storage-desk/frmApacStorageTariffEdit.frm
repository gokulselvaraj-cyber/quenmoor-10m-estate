VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmApacStorageTariffEdit 
   Caption         =   "Apac Storage Tariff"
   ClientHeight    =   4560
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmApacStorageTariffEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   4560
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblTariffNo 
      Caption         =   "Tariff no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtTariffNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   1800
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
      Width           =   3600
   End
   Begin VB.Label lblCountryCode 
      Caption         =   "Country code:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.ComboBox cboCountryCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   1800
   End
   Begin VB.Label lblCancelledFlag 
      Caption         =   "Cancelled flag:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.CheckBox chkCancelledFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   1800
   End
   Begin VB.Label lblVoyageRef 
      Caption         =   "Voyage ref:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtVoyageRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   2400
   End
   Begin VB.Label lblStatusCode 
      Caption         =   "Status code:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.ComboBox cboStatusCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   1800
   End
   Begin VB.Label lblDeductibleAmount 
      Caption         =   "Deductible amount:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtDeductibleAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   2400
   End
   Begin VB.CommandButton cmdSave 
      Caption         =   "&Save"
      Height          =   375
      Left            =   4200
      TabIndex        =   7
      Top             =   3600
      Width           =   1215
   End
   Begin VB.CommandButton cmdCancel 
      Caption         =   "&Cancel"
      Height          =   375
      Left            =   5500
      TabIndex        =   8
      Top             =   3600
      Width           =   1215
   End
End
Attribute VB_Name = "frmApacStorageTariffEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_TariffNo As String
Private m_StorageRef As String
Private m_CountryCode As String
Private m_CancelledFlag As String
Private m_VoyageRef As String
Private m_StatusCode As String
Private m_DeductibleAmount As String
Private m_ReserveAmount As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine reverses apac storage tariff for the quarter-end accrual
' Changed: 1997-03-05 AJS
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Apac Storage Tariff - " & modSession.CurrentUser
    FillCodeList cboCountryCode, "COUNTRY_CODE"
    FillCodeList cboStatusCode, "STATUS_CODE"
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
    If Not ValidateTariffNo() Then Exit Function
    If Not ValidateStorageRef() Then Exit Function
    If Not ValidateCountryCode() Then Exit Function
    If Not ValidateCancelledFlag() Then Exit Function
    If Not ValidateVoyageRef() Then Exit Function
    If Not ValidateStatusCode() Then Exit Function
    If Not ValidateDeductibleAmount() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE APAC_STORAGE_TARIFF SET STORAGE_REF = '" & Replace(txtStorageRef.Text, "'", "''") & "' WHERE TARIFF_NO = '" & m_TariffNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtTariffNo_Change()
    m_Dirty = True
End Sub

Private Sub txtStorageRef_Change()
    m_Dirty = True
End Sub

Private Sub cboCountryCode_Change()
    m_Dirty = True
End Sub

Private Sub chkCancelledFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtVoyageRef_Change()
    m_Dirty = True
End Sub

Private Sub cboStatusCode_Change()
    m_Dirty = True
End Sub

Private Sub txtDeductibleAmount_Change()
    m_Dirty = True
End Sub

Private Function ValidateTariffNo() As Boolean
    On Error GoTo ErrHandler
    ValidateTariffNo = False
    If Len(Trim$(txtTariffNo.Text)) = 0 Then
        MsgBox "Tariff no is required.", vbExclamation, App.Title
        txtTariffNo.SetFocus
        Exit Function
    End If
    If Len(txtTariffNo.Text) > 12 Then
        MsgBox "Tariff no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateTariffNo = True
    Exit Function
ErrHandler:
    LogError "ValidateTariffNo", Err.Number, Err.Description
    ValidateTariffNo = False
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

Private Function ValidateCountryCode() As Boolean
    On Error GoTo ErrHandler
    ValidateCountryCode = False
    If Len(Trim$(cboCountryCode.Text)) = 0 Then
        MsgBox "Country code is required.", vbExclamation, App.Title
        cboCountryCode.SetFocus
        Exit Function
    End If
    If Len(cboCountryCode.Text) > 2 Then
        MsgBox "Country code may not exceed 2 characters.", vbExclamation
        Exit Function
    End If
    ValidateCountryCode = True
    Exit Function
ErrHandler:
    LogError "ValidateCountryCode", Err.Number, Err.Description
    ValidateCountryCode = False
End Function

Private Function ValidateCancelledFlag() As Boolean
    On Error GoTo ErrHandler
    ValidateCancelledFlag = False
    ' flag fields need no validation
    ValidateCancelledFlag = True
    Exit Function
ErrHandler:
    LogError "ValidateCancelledFlag", Err.Number, Err.Description
    ValidateCancelledFlag = False
End Function

Private Function ValidateVoyageRef() As Boolean
    On Error GoTo ErrHandler
    ValidateVoyageRef = False
    If Len(Trim$(txtVoyageRef.Text)) = 0 Then
        MsgBox "Voyage ref is required.", vbExclamation, App.Title
        txtVoyageRef.SetFocus
        Exit Function
    End If
    If Len(txtVoyageRef.Text) > 16 Then
        MsgBox "Voyage ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateVoyageRef = True
    Exit Function
ErrHandler:
    LogError "ValidateVoyageRef", Err.Number, Err.Description
    ValidateVoyageRef = False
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

Private Function ValidateDeductibleAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateDeductibleAmount = False
    If Not IsNumeric(txtDeductibleAmount.Text) Then
        MsgBox "Deductible amount must be a number.", vbExclamation
        txtDeductibleAmount.SetFocus
        Exit Function
    End If
    If CCur(txtDeductibleAmount.Text) < 0 Or CCur(txtDeductibleAmount.Text) > 99999 Then
        MsgBox "Deductible amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateDeductibleAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateDeductibleAmount", Err.Number, Err.Description
    ValidateDeductibleAmount = False
End Function

Public Function CheckApacStorageTariff61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageTariff61 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacStorageTariff61 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageTariff61 = "REVIEW"
        Case Else
            CheckApacStorageTariff61 = "OK"
    End Select
End Function

Private Function ValidateTariffNo2() As Boolean
    On Error GoTo ErrHandler
    ValidateTariffNo2 = False
    If Len(Trim$(txtTariffNo.Text)) = 0 Then
        MsgBox "Tariff no is required.", vbExclamation, App.Title
        txtTariffNo.SetFocus
        Exit Function
    End If
    If Len(txtTariffNo.Text) > 12 Then
        MsgBox "Tariff no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateTariffNo2 = True
    Exit Function
ErrHandler:
    LogError "ValidateTariffNo2", Err.Number, Err.Description
    ValidateTariffNo2 = False
End Function

