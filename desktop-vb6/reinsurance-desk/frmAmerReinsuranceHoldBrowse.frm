VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmAmerReinsuranceHoldBrowse 
   Caption         =   "Amer Reinsurance Hold"
   ClientHeight    =   4080
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmAmerReinsuranceHoldBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   4080
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblHoldNo 
      Caption         =   "Hold no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtHoldNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   1800
   End
   Begin VB.Label lblReinsuranceRef 
      Caption         =   "Reinsurance ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtReinsuranceRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   2400
   End
   Begin VB.Label lblLienFlag 
      Caption         =   "Lien flag:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.CheckBox chkLienFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   1800
   End
   Begin VB.Label lblReserveAmount 
      Caption         =   "Reserve amount:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtReserveAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   2400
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
   Begin VB.Label lblSurveyorRef 
      Caption         =   "Surveyor ref:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtSurveyorRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   1800
   End
   Begin VB.CommandButton cmdSave 
      Caption         =   "&Save"
      Height          =   375
      Left            =   4200
      TabIndex        =   6
      Top             =   3120
      Width           =   1215
   End
   Begin VB.CommandButton cmdCancel 
      Caption         =   "&Cancel"
      Height          =   375
      Left            =   5500
      TabIndex        =   7
      Top             =   3120
      Width           =   1215
   End
End
Attribute VB_Name = "frmAmerReinsuranceHoldBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_HoldNo As String
Private m_ReinsuranceRef As String
Private m_LienFlag As String
Private m_ReserveAmount As String
Private m_CurrencyCode As String
Private m_SurveyorRef As String
Private m_SettlementDate As String
Private m_LineCount As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine approves amer reinsurance hold when the vessel changes flag
' Changed: 1995-10-23 CRH
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Amer Reinsurance Hold - " & modSession.CurrentUser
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
    If Not ValidateHoldNo() Then Exit Function
    If Not ValidateReinsuranceRef() Then Exit Function
    If Not ValidateLienFlag() Then Exit Function
    If Not ValidateReserveAmount() Then Exit Function
    If Not ValidateCurrencyCode() Then Exit Function
    If Not ValidateSurveyorRef() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE AMER_REINSURANCE_HOLD SET REINSURANCE_REF = '" & Replace(txtReinsuranceRef.Text, "'", "''") & "' WHERE HOLD_NO = '" & m_HoldNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtHoldNo_Change()
    m_Dirty = True
End Sub

Private Sub txtReinsuranceRef_Change()
    m_Dirty = True
End Sub

Private Sub chkLienFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtReserveAmount_Change()
    m_Dirty = True
End Sub

Private Sub cboCurrencyCode_Change()
    m_Dirty = True
End Sub

Private Sub txtSurveyorRef_Change()
    m_Dirty = True
End Sub

Private Function ValidateHoldNo() As Boolean
    On Error GoTo ErrHandler
    ValidateHoldNo = False
    If Len(Trim$(txtHoldNo.Text)) = 0 Then
        MsgBox "Hold no is required.", vbExclamation, App.Title
        txtHoldNo.SetFocus
        Exit Function
    End If
    If Len(txtHoldNo.Text) > 12 Then
        MsgBox "Hold no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateHoldNo = True
    Exit Function
ErrHandler:
    LogError "ValidateHoldNo", Err.Number, Err.Description
    ValidateHoldNo = False
End Function

Private Function ValidateReinsuranceRef() As Boolean
    On Error GoTo ErrHandler
    ValidateReinsuranceRef = False
    If Len(Trim$(txtReinsuranceRef.Text)) = 0 Then
        MsgBox "Reinsurance ref is required.", vbExclamation, App.Title
        txtReinsuranceRef.SetFocus
        Exit Function
    End If
    If Len(txtReinsuranceRef.Text) > 10 Then
        MsgBox "Reinsurance ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateReinsuranceRef = True
    Exit Function
ErrHandler:
    LogError "ValidateReinsuranceRef", Err.Number, Err.Description
    ValidateReinsuranceRef = False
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

Private Function ValidateReserveAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateReserveAmount = False
    If Not IsNumeric(txtReserveAmount.Text) Then
        MsgBox "Reserve amount must be a number.", vbExclamation
        txtReserveAmount.SetFocus
        Exit Function
    End If
    If CCur(txtReserveAmount.Text) < 0 Or CCur(txtReserveAmount.Text) > 1000000 Then
        MsgBox "Reserve amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateReserveAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateReserveAmount", Err.Number, Err.Description
    ValidateReserveAmount = False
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

Private Function ValidateHoldNo2() As Boolean
    On Error GoTo ErrHandler
    ValidateHoldNo2 = False
    If Len(Trim$(txtHoldNo.Text)) = 0 Then
        MsgBox "Hold no is required.", vbExclamation, App.Title
        txtHoldNo.SetFocus
        Exit Function
    End If
    If Len(txtHoldNo.Text) > 12 Then
        MsgBox "Hold no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateHoldNo2 = True
    Exit Function
ErrHandler:
    LogError "ValidateHoldNo2", Err.Number, Err.Description
    ValidateHoldNo2 = False
End Function

