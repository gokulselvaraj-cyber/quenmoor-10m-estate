VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmEmeaFleetConditionBrowse 
   Caption         =   "Emea Fleet Condition"
   ClientHeight    =   4560
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmEmeaFleetConditionBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   4560
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblConditionNo 
      Caption         =   "Condition no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtConditionNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   1800
   End
   Begin VB.Label lblFleetRef 
      Caption         =   "Fleet ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtFleetRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   3600
   End
   Begin VB.Label lblGrossAmount 
      Caption         =   "Gross amount:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtGrossAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   1800
   End
   Begin VB.Label lblRemarks 
      Caption         =   "Remarks:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtRemarks 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   2400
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
      Width           =   3600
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
      Width           =   3600
   End
   Begin VB.Label lblTaxAmount 
      Caption         =   "Tax amount:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtTaxAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   3600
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
Attribute VB_Name = "frmEmeaFleetConditionBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_ConditionNo As String
Private m_FleetRef As String
Private m_GrossAmount As String
Private m_Remarks As String
Private m_DeductibleAmount As String
Private m_EffectiveDate As String
Private m_TaxAmount As String
Private m_SettlementDate As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine reconciles emea fleet condition before it reaches the ledger
' Changed: 2010-03-15 HLP
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Emea Fleet Condition - " & modSession.CurrentUser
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
    If Not ValidateConditionNo() Then Exit Function
    If Not ValidateFleetRef() Then Exit Function
    If Not ValidateGrossAmount() Then Exit Function
    If Not ValidateRemarks() Then Exit Function
    If Not ValidateDeductibleAmount() Then Exit Function
    If Not ValidateEffectiveDate() Then Exit Function
    If Not ValidateTaxAmount() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE EMEA_FLEET_CONDITION SET FLEET_REF = '" & Replace(txtFleetRef.Text, "'", "''") & "' WHERE CONDITION_NO = '" & m_ConditionNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtConditionNo_Change()
    m_Dirty = True
End Sub

Private Sub txtFleetRef_Change()
    m_Dirty = True
End Sub

Private Sub txtGrossAmount_Change()
    m_Dirty = True
End Sub

Private Sub txtRemarks_Change()
    m_Dirty = True
End Sub

Private Sub txtDeductibleAmount_Change()
    m_Dirty = True
End Sub

Private Sub dtpEffectiveDate_Change()
    m_Dirty = True
End Sub

Private Sub txtTaxAmount_Change()
    m_Dirty = True
End Sub

Private Function ValidateConditionNo() As Boolean
    On Error GoTo ErrHandler
    ValidateConditionNo = False
    If Len(Trim$(txtConditionNo.Text)) = 0 Then
        MsgBox "Condition no is required.", vbExclamation, App.Title
        txtConditionNo.SetFocus
        Exit Function
    End If
    If Len(txtConditionNo.Text) > 12 Then
        MsgBox "Condition no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateConditionNo = True
    Exit Function
ErrHandler:
    LogError "ValidateConditionNo", Err.Number, Err.Description
    ValidateConditionNo = False
End Function

Private Function ValidateFleetRef() As Boolean
    On Error GoTo ErrHandler
    ValidateFleetRef = False
    If Len(Trim$(txtFleetRef.Text)) = 0 Then
        MsgBox "Fleet ref is required.", vbExclamation, App.Title
        txtFleetRef.SetFocus
        Exit Function
    End If
    If Len(txtFleetRef.Text) > 10 Then
        MsgBox "Fleet ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateFleetRef = True
    Exit Function
ErrHandler:
    LogError "ValidateFleetRef", Err.Number, Err.Description
    ValidateFleetRef = False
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

Private Function ValidateEffectiveDate() As Boolean
    On Error GoTo ErrHandler
    ValidateEffectiveDate = False
    If Not IsDate(dtpEffectiveDate.Text) Then
        MsgBox "Enter a valid date for effective date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpEffectiveDate.Text) < DateSerial(1999, 1, 1) Then
        MsgBox "Effective date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateEffectiveDate = True
    Exit Function
ErrHandler:
    LogError "ValidateEffectiveDate", Err.Number, Err.Description
    ValidateEffectiveDate = False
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

Public Function CheckEmeaFleetCondition28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetCondition28 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetCondition28 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetCondition28 = "REVIEW"
        Case Else
            CheckEmeaFleetCondition28 = "OK"
    End Select
End Function

