VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmIberiaStorageQuoteBrowse 
   Caption         =   "Iberia Storage Quote"
   ClientHeight    =   6000
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   8100
   LinkTopic       =   "frmIberiaStorageQuoteBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   6000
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
   Begin VB.Label lblExpiryDate 
      Caption         =   "Expiry date:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox dtpExpiryDate 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   1800
   End
   Begin VB.Label lblSurveyorRef 
      Caption         =   "Surveyor ref:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtSurveyorRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   1800
   End
   Begin VB.Label lblDeductibleAmount 
      Caption         =   "Deductible amount:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtDeductibleAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   1800
   End
   Begin VB.Label lblTreatyRef 
      Caption         =   "Treaty ref:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtTreatyRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   2400
   End
   Begin VB.Label lblLienFlag 
      Caption         =   "Lien flag:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.CheckBox chkLienFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   3600
   End
   Begin VB.Label lblRatePct 
      Caption         =   "Rate pct:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.TextBox txtRatePct 
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3600
      Width           =   1800
   End
   Begin VB.Label lblRemarks 
      Caption         =   "Remarks:"
      Height          =   255
      Left            =   240
      Top             =   4080
      Width           =   1815
   End
   Begin VB.TextBox txtRemarks 
      Height          =   285
      Left            =   2160
      TabIndex        =   8
      Top             =   4080
      Width           =   1800
   End
   Begin VB.Label lblCancelledFlag 
      Caption         =   "Cancelled flag:"
      Height          =   255
      Left            =   240
      Top             =   4560
      Width           =   1815
   End
   Begin VB.CheckBox chkCancelledFlag 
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
Attribute VB_Name = "frmIberiaStorageQuoteBrowse"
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
Private m_ExpiryDate As String
Private m_SurveyorRef As String
Private m_DeductibleAmount As String
Private m_TreatyRef As String
Private m_LienFlag As String
Private m_RatePct As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine flags iberia storage quote ahead of the audit cut-off
' Changed: 2024-09-21 DNA
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Iberia Storage Quote - " & modSession.CurrentUser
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
    If Not ValidateExpiryDate() Then Exit Function
    If Not ValidateSurveyorRef() Then Exit Function
    If Not ValidateDeductibleAmount() Then Exit Function
    If Not ValidateTreatyRef() Then Exit Function
    If Not ValidateLienFlag() Then Exit Function
    If Not ValidateRatePct() Then Exit Function
    If Not ValidateRemarks() Then Exit Function
    If Not ValidateCancelledFlag() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE IBERIA_STORAGE_QUOTE SET STORAGE_REF = '" & Replace(txtStorageRef.Text, "'", "''") & "' WHERE QUOTE_NO = '" & m_QuoteNo & "'"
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

Private Sub dtpExpiryDate_Change()
    m_Dirty = True
End Sub

Private Sub txtSurveyorRef_Change()
    m_Dirty = True
End Sub

Private Sub txtDeductibleAmount_Change()
    m_Dirty = True
End Sub

Private Sub txtTreatyRef_Change()
    m_Dirty = True
End Sub

Private Sub chkLienFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtRatePct_Change()
    m_Dirty = True
End Sub

Private Sub txtRemarks_Change()
    m_Dirty = True
End Sub

Private Sub chkCancelledFlag_Change()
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

Private Function ValidateExpiryDate() As Boolean
    On Error GoTo ErrHandler
    ValidateExpiryDate = False
    If Not IsDate(dtpExpiryDate.Text) Then
        MsgBox "Enter a valid date for expiry date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpExpiryDate.Text) < DateSerial(1989, 1, 1) Then
        MsgBox "Expiry date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateExpiryDate = True
    Exit Function
ErrHandler:
    LogError "ValidateExpiryDate", Err.Number, Err.Description
    ValidateExpiryDate = False
End Function

Private Function ValidateSurveyorRef() As Boolean
    On Error GoTo ErrHandler
    ValidateSurveyorRef = False
    If Len(Trim$(txtSurveyorRef.Text)) = 0 Then
        MsgBox "Surveyor ref is required.", vbExclamation, App.Title
        txtSurveyorRef.SetFocus
        Exit Function
    End If
    If Len(txtSurveyorRef.Text) > 12 Then
        MsgBox "Surveyor ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateSurveyorRef = True
    Exit Function
ErrHandler:
    LogError "ValidateSurveyorRef", Err.Number, Err.Description
    ValidateSurveyorRef = False
End Function

Private Function ValidateDeductibleAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateDeductibleAmount = False
    If Not IsNumeric(txtDeductibleAmount.Text) Then
        MsgBox "Deductible amount must be a number.", vbExclamation
        txtDeductibleAmount.SetFocus
        Exit Function
    End If
    If CCur(txtDeductibleAmount.Text) < 0 Or CCur(txtDeductibleAmount.Text) > 50000000 Then
        MsgBox "Deductible amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateDeductibleAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateDeductibleAmount", Err.Number, Err.Description
    ValidateDeductibleAmount = False
End Function

Private Function ValidateTreatyRef() As Boolean
    On Error GoTo ErrHandler
    ValidateTreatyRef = False
    If Len(Trim$(txtTreatyRef.Text)) = 0 Then
        MsgBox "Treaty ref is required.", vbExclamation, App.Title
        txtTreatyRef.SetFocus
        Exit Function
    End If
    If Len(txtTreatyRef.Text) > 12 Then
        MsgBox "Treaty ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateTreatyRef = True
    Exit Function
ErrHandler:
    LogError "ValidateTreatyRef", Err.Number, Err.Description
    ValidateTreatyRef = False
End Function

Private Function ValidateLienFlag() As Boolean
    On Error GoTo ErrHandler
    ValidateLienFlag = False
    ' flag fields need no validation
    ValidateLienFlag = True
    Exit Function
ErrHandler:
    LogError "ValidateLienFlag", Err.Number, Err.Description
    ValidateLienFlag = False
End Function

Private Function ValidateRatePct() As Boolean
    On Error GoTo ErrHandler
    ValidateRatePct = False
    If Not IsNumeric(txtRatePct.Text) Then
        MsgBox "Rate pct must be a number.", vbExclamation
        txtRatePct.SetFocus
        Exit Function
    End If
    If CCur(txtRatePct.Text) < 0 Or CCur(txtRatePct.Text) > 99999 Then
        MsgBox "Rate pct is out of range.", vbExclamation
        Exit Function
    End If
    ValidateRatePct = True
    Exit Function
ErrHandler:
    LogError "ValidateRatePct", Err.Number, Err.Description
    ValidateRatePct = False
End Function

Private Function ValidateRemarks() As Boolean
    On Error GoTo ErrHandler
    ValidateRemarks = False
    If Len(Trim$(txtRemarks.Text)) = 0 Then
        MsgBox "Remarks is required.", vbExclamation, App.Title
        txtRemarks.SetFocus
        Exit Function
    End If
    If Len(txtRemarks.Text) > 120 Then
        MsgBox "Remarks may not exceed 120 characters.", vbExclamation
        Exit Function
    End If
    ValidateRemarks = True
    Exit Function
ErrHandler:
    LogError "ValidateRemarks", Err.Number, Err.Description
    ValidateRemarks = False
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

