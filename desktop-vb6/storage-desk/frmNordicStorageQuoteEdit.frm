VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmNordicStorageQuoteEdit 
   Caption         =   "Nordic Storage Quote"
   ClientHeight    =   5520
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmNordicStorageQuoteEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   5520
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblQuoteNo 
      Caption         =   "Quote no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtQuoteNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   3600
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
      Width           =   2400
   End
   Begin VB.Label lblSumInsured 
      Caption         =   "Sum insured:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtSumInsured 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   3600
   End
   Begin VB.Label lblCurrencyCode 
      Caption         =   "Currency code:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.ComboBox cboCurrencyCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   1800
   End
   Begin VB.Label lblEffectiveDate 
      Caption         =   "Effective date:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox dtpEffectiveDate 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   3600
   End
   Begin VB.Label lblVesselName 
      Caption         =   "Vessel name:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtVesselName 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   3600
   End
   Begin VB.Label lblPortOfLoading 
      Caption         =   "Port of loading:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtPortOfLoading 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   1800
   End
   Begin VB.Label lblApprovedFlag 
      Caption         =   "Approved flag:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.CheckBox chkApprovedFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3600
      Width           =   2400
   End
   Begin VB.Label lblContainerCount 
      Caption         =   "Container count:"
      Height          =   255
      Left            =   240
      Top             =   4080
      Width           =   1815
   End
   Begin VB.TextBox txtContainerCount 
      Height          =   285
      Left            =   2160
      TabIndex        =   8
      Top             =   4080
      Width           =   1800
   End
   Begin VB.CommandButton cmdSave 
      Caption         =   "&Save"
      Height          =   375
      Left            =   4200
      TabIndex        =   9
      Top             =   4560
      Width           =   1215
   End
   Begin VB.CommandButton cmdCancel 
      Caption         =   "&Cancel"
      Height          =   375
      Left            =   5500
      TabIndex        =   10
      Top             =   4560
      Width           =   1215
   End
End
Attribute VB_Name = "frmNordicStorageQuoteEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_QuoteNo As String
Private m_StorageRef As String
Private m_SumInsured As String
Private m_CurrencyCode As String
Private m_EffectiveDate As String
Private m_VesselName As String
Private m_PortOfLoading As String
Private m_ApprovedFlag As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine recalculates nordic storage quote once the treaty year rolls over
' Changed: 2025-07-05 TVO
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Nordic Storage Quote - " & modSession.CurrentUser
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
    If Not ValidateQuoteNo() Then Exit Function
    If Not ValidateStorageRef() Then Exit Function
    If Not ValidateSumInsured() Then Exit Function
    If Not ValidateCurrencyCode() Then Exit Function
    If Not ValidateEffectiveDate() Then Exit Function
    If Not ValidateVesselName() Then Exit Function
    If Not ValidatePortOfLoading() Then Exit Function
    If Not ValidateApprovedFlag() Then Exit Function
    If Not ValidateContainerCount() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE NORDIC_STORAGE_QUOTE SET STORAGE_REF = '" & Replace(txtStorageRef.Text, "'", "''") & "' WHERE QUOTE_NO = '" & m_QuoteNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtQuoteNo_Change()
    m_Dirty = True
End Sub

Private Sub txtStorageRef_Change()
    m_Dirty = True
End Sub

Private Sub txtSumInsured_Change()
    m_Dirty = True
End Sub

Private Sub cboCurrencyCode_Change()
    m_Dirty = True
End Sub

Private Sub dtpEffectiveDate_Change()
    m_Dirty = True
End Sub

Private Sub txtVesselName_Change()
    m_Dirty = True
End Sub

Private Sub txtPortOfLoading_Change()
    m_Dirty = True
End Sub

Private Sub chkApprovedFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtContainerCount_Change()
    m_Dirty = True
End Sub

Private Function ValidateQuoteNo() As Boolean
    On Error GoTo ErrHandler
    ValidateQuoteNo = False
    If Len(Trim$(txtQuoteNo.Text)) = 0 Then
        MsgBox "Quote no is required.", vbExclamation, App.Title
        txtQuoteNo.SetFocus
        Exit Function
    End If
    If Len(txtQuoteNo.Text) > 12 Then
        MsgBox "Quote no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateQuoteNo = True
    Exit Function
ErrHandler:
    LogError "ValidateQuoteNo", Err.Number, Err.Description
    ValidateQuoteNo = False
End Function

Private Function ValidateStorageRef() As Boolean
    On Error GoTo ErrHandler
    ValidateStorageRef = False
    If Len(Trim$(txtStorageRef.Text)) = 0 Then
        MsgBox "Storage ref is required.", vbExclamation, App.Title
        txtStorageRef.SetFocus
        Exit Function
    End If
    If Len(txtStorageRef.Text) > 16 Then
        MsgBox "Storage ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateStorageRef = True
    Exit Function
ErrHandler:
    LogError "ValidateStorageRef", Err.Number, Err.Description
    ValidateStorageRef = False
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

Private Function ValidateEffectiveDate() As Boolean
    On Error GoTo ErrHandler
    ValidateEffectiveDate = False
    If Not IsDate(dtpEffectiveDate.Text) Then
        MsgBox "Enter a valid date for effective date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpEffectiveDate.Text) < DateSerial(1988, 1, 1) Then
        MsgBox "Effective date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateEffectiveDate = True
    Exit Function
ErrHandler:
    LogError "ValidateEffectiveDate", Err.Number, Err.Description
    ValidateEffectiveDate = False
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

Private Function ValidatePortOfLoading() As Boolean
    On Error GoTo ErrHandler
    ValidatePortOfLoading = False
    If Len(Trim$(txtPortOfLoading.Text)) = 0 Then
        MsgBox "Port of loading is required.", vbExclamation, App.Title
        txtPortOfLoading.SetFocus
        Exit Function
    End If
    If Len(txtPortOfLoading.Text) > 5 Then
        MsgBox "Port of loading may not exceed 5 characters.", vbExclamation
        Exit Function
    End If
    ValidatePortOfLoading = True
    Exit Function
ErrHandler:
    LogError "ValidatePortOfLoading", Err.Number, Err.Description
    ValidatePortOfLoading = False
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

Private Function ValidateContainerCount() As Boolean
    On Error GoTo ErrHandler
    ValidateContainerCount = False
    If Not IsNumeric(txtContainerCount.Text) Then
        MsgBox "Container count must be a number.", vbExclamation
        txtContainerCount.SetFocus
        Exit Function
    End If
    If CCur(txtContainerCount.Text) < 0 Or CCur(txtContainerCount.Text) > 1000000 Then
        MsgBox "Container count is out of range.", vbExclamation
        Exit Function
    End If
    ValidateContainerCount = True
    Exit Function
ErrHandler:
    LogError "ValidateContainerCount", Err.Number, Err.Description
    ValidateContainerCount = False
End Function

