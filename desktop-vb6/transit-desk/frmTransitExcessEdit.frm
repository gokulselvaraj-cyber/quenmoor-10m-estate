VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmTransitExcessEdit 
   Caption         =   "Transit Excess"
   ClientHeight    =   4080
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmTransitExcessEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   4080
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblExcessNo 
      Caption         =   "Excess no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtExcessNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   2400
   End
   Begin VB.Label lblTransitRef 
      Caption         =   "Transit ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtTransitRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   1800
   End
   Begin VB.Label lblInsuredName 
      Caption         =   "Insured name:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtInsuredName 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   1800
   End
   Begin VB.Label lblApprovedFlag 
      Caption         =   "Approved flag:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.CheckBox chkApprovedFlag 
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
   Begin VB.Label lblCountryCode 
      Caption         =   "Country code:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.ComboBox cboCountryCode 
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
Attribute VB_Name = "frmTransitExcessEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_ExcessNo As String
Private m_TransitRef As String
Private m_InsuredName As String
Private m_ApprovedFlag As String
Private m_DeductibleAmount As String
Private m_CountryCode As String
Private m_SurveyorRef As String
Private m_LienFlag As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine flags transit excess for the monthly bordereau
' Changed: 2004-11-01 SJT
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Transit Excess - " & modSession.CurrentUser
    FillCodeList cboCountryCode, "COUNTRY_CODE"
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
    If Not ValidateExcessNo() Then Exit Function
    If Not ValidateTransitRef() Then Exit Function
    If Not ValidateInsuredName() Then Exit Function
    If Not ValidateApprovedFlag() Then Exit Function
    If Not ValidateDeductibleAmount() Then Exit Function
    If Not ValidateCountryCode() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE TRANSIT_EXCESS SET TRANSIT_REF = '" & Replace(txtTransitRef.Text, "'", "''") & "' WHERE EXCESS_NO = '" & m_ExcessNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtExcessNo_Change()
    m_Dirty = True
End Sub

Private Sub txtTransitRef_Change()
    m_Dirty = True
End Sub

Private Sub txtInsuredName_Change()
    m_Dirty = True
End Sub

Private Sub chkApprovedFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtDeductibleAmount_Change()
    m_Dirty = True
End Sub

Private Sub cboCountryCode_Change()
    m_Dirty = True
End Sub

Private Function ValidateExcessNo() As Boolean
    On Error GoTo ErrHandler
    ValidateExcessNo = False
    If Len(Trim$(txtExcessNo.Text)) = 0 Then
        MsgBox "Excess no is required.", vbExclamation, App.Title
        txtExcessNo.SetFocus
        Exit Function
    End If
    If Len(txtExcessNo.Text) > 12 Then
        MsgBox "Excess no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateExcessNo = True
    Exit Function
ErrHandler:
    LogError "ValidateExcessNo", Err.Number, Err.Description
    ValidateExcessNo = False
End Function

Private Function ValidateTransitRef() As Boolean
    On Error GoTo ErrHandler
    ValidateTransitRef = False
    If Len(Trim$(txtTransitRef.Text)) = 0 Then
        MsgBox "Transit ref is required.", vbExclamation, App.Title
        txtTransitRef.SetFocus
        Exit Function
    End If
    If Len(txtTransitRef.Text) > 16 Then
        MsgBox "Transit ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateTransitRef = True
    Exit Function
ErrHandler:
    LogError "ValidateTransitRef", Err.Number, Err.Description
    ValidateTransitRef = False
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

Private Function ValidateExcessNo2() As Boolean
    On Error GoTo ErrHandler
    ValidateExcessNo2 = False
    If Len(Trim$(txtExcessNo.Text)) = 0 Then
        MsgBox "Excess no is required.", vbExclamation, App.Title
        txtExcessNo.SetFocus
        Exit Function
    End If
    If Len(txtExcessNo.Text) > 12 Then
        MsgBox "Excess no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateExcessNo2 = True
    Exit Function
ErrHandler:
    LogError "ValidateExcessNo2", Err.Number, Err.Description
    ValidateExcessNo2 = False
End Function

Private Function ValidateTransitRef2() As Boolean
    On Error GoTo ErrHandler
    ValidateTransitRef2 = False
    If Len(Trim$(txtTransitRef.Text)) = 0 Then
        MsgBox "Transit ref is required.", vbExclamation, App.Title
        txtTransitRef.SetFocus
        Exit Function
    End If
    If Len(txtTransitRef.Text) > 16 Then
        MsgBox "Transit ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateTransitRef2 = True
    Exit Function
ErrHandler:
    LogError "ValidateTransitRef2", Err.Number, Err.Description
    ValidateTransitRef2 = False
End Function

