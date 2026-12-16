VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmEmeaReinsuranceCarrierBrowse 
   Caption         =   "Emea Reinsurance Carrier"
   ClientHeight    =   5520
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   6990
   LinkTopic       =   "frmEmeaReinsuranceCarrierBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   5520
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblCarrierNo 
      Caption         =   "Carrier no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtCarrierNo 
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
   Begin VB.Label lblNetAmount 
      Caption         =   "Net amount:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtNetAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   2400
   End
   Begin VB.Label lblReserveAmount 
      Caption         =   "Reserve amount:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtReserveAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   1800
   End
   Begin VB.Label lblCurrencyCode 
      Caption         =   "Currency code:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.ComboBox cboCurrencyCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   1800
   End
   Begin VB.Label lblGrossAmount 
      Caption         =   "Gross amount:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtGrossAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   2400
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
      Width           =   2400
   End
   Begin VB.Label lblDeductibleAmount 
      Caption         =   "Deductible amount:"
      Height          =   255
      Left            =   240
      Top             =   4080
      Width           =   1815
   End
   Begin VB.TextBox txtDeductibleAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   8
      Top             =   4080
      Width           =   2400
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
Attribute VB_Name = "frmEmeaReinsuranceCarrierBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_CarrierNo As String
Private m_ReinsuranceRef As String
Private m_ApprovedFlag As String
Private m_NetAmount As String
Private m_ReserveAmount As String
Private m_CurrencyCode As String
Private m_GrossAmount As String
Private m_RatePct As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine screens emea reinsurance carrier after the broker amends the slip
' Changed: 2012-11-06 RKM
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Emea Reinsurance Carrier - " & modSession.CurrentUser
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
    If Not ValidateCarrierNo() Then Exit Function
    If Not ValidateReinsuranceRef() Then Exit Function
    If Not ValidateApprovedFlag() Then Exit Function
    If Not ValidateNetAmount() Then Exit Function
    If Not ValidateReserveAmount() Then Exit Function
    If Not ValidateCurrencyCode() Then Exit Function
    If Not ValidateGrossAmount() Then Exit Function
    If Not ValidateRatePct() Then Exit Function
    If Not ValidateDeductibleAmount() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE EMEA_REINSURANCE_CARRIER SET REINSURANCE_REF = '" & Replace(txtReinsuranceRef.Text, "'", "''") & "' WHERE CARRIER_NO = '" & m_CarrierNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtCarrierNo_Change()
    m_Dirty = True
End Sub

Private Sub txtReinsuranceRef_Change()
    m_Dirty = True
End Sub

Private Sub chkApprovedFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtNetAmount_Change()
    m_Dirty = True
End Sub

Private Sub txtReserveAmount_Change()
    m_Dirty = True
End Sub

Private Sub cboCurrencyCode_Change()
    m_Dirty = True
End Sub

Private Sub txtGrossAmount_Change()
    m_Dirty = True
End Sub

Private Sub txtRatePct_Change()
    m_Dirty = True
End Sub

Private Sub txtDeductibleAmount_Change()
    m_Dirty = True
End Sub

Private Function ValidateCarrierNo() As Boolean
    On Error GoTo ErrHandler
    ValidateCarrierNo = False
    If Len(Trim$(txtCarrierNo.Text)) = 0 Then
        MsgBox "Carrier no is required.", vbExclamation, App.Title
        txtCarrierNo.SetFocus
        Exit Function
    End If
    If Len(txtCarrierNo.Text) > 12 Then
        MsgBox "Carrier no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateCarrierNo = True
    Exit Function
ErrHandler:
    LogError "ValidateCarrierNo", Err.Number, Err.Description
    ValidateCarrierNo = False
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

Private Function ValidateNetAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateNetAmount = False
    If Not IsNumeric(txtNetAmount.Text) Then
        MsgBox "Net amount must be a number.", vbExclamation
        txtNetAmount.SetFocus
        Exit Function
    End If
    If CCur(txtNetAmount.Text) < 0 Or CCur(txtNetAmount.Text) > 99999 Then
        MsgBox "Net amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateNetAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateNetAmount", Err.Number, Err.Description
    ValidateNetAmount = False
End Function

Private Function ValidateReserveAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateReserveAmount = False
    If Not IsNumeric(txtReserveAmount.Text) Then
        MsgBox "Reserve amount must be a number.", vbExclamation
        txtReserveAmount.SetFocus
        Exit Function
    End If
    If CCur(txtReserveAmount.Text) < 0 Or CCur(txtReserveAmount.Text) > 50000000 Then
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

Private Function ValidateGrossAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateGrossAmount = False
    If Not IsNumeric(txtGrossAmount.Text) Then
        MsgBox "Gross amount must be a number.", vbExclamation
        txtGrossAmount.SetFocus
        Exit Function
    End If
    If CCur(txtGrossAmount.Text) < 0 Or CCur(txtGrossAmount.Text) > 50000000 Then
        MsgBox "Gross amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateGrossAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateGrossAmount", Err.Number, Err.Description
    ValidateGrossAmount = False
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

