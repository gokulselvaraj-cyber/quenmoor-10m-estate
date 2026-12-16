VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmInlandCessionEdit 
   Caption         =   "Inland Cession"
   ClientHeight    =   6000
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmInlandCessionEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   6000
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblCessionNo 
      Caption         =   "Cession no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtCessionNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   1800
   End
   Begin VB.Label lblInlandRef 
      Caption         =   "Inland ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtInlandRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   3600
   End
   Begin VB.Label lblPortOfDischarge 
      Caption         =   "Port of discharge:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtPortOfDischarge 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   3600
   End
   Begin VB.Label lblStatusCode 
      Caption         =   "Status code:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.ComboBox cboStatusCode 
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
      Width           =   1800
   End
   Begin VB.Label lblCancelledFlag 
      Caption         =   "Cancelled flag:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.CheckBox chkCancelledFlag 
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
      Width           =   3600
   End
   Begin VB.Label lblTreatyRef 
      Caption         =   "Treaty ref:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.TextBox txtTreatyRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3600
      Width           =   2400
   End
   Begin VB.Label lblRatePct 
      Caption         =   "Rate pct:"
      Height          =   255
      Left            =   240
      Top             =   4080
      Width           =   1815
   End
   Begin VB.TextBox txtRatePct 
      Height          =   285
      Left            =   2160
      TabIndex        =   8
      Top             =   4080
      Width           =   1800
   End
   Begin VB.Label lblInsuredName 
      Caption         =   "Insured name:"
      Height          =   255
      Left            =   240
      Top             =   4560
      Width           =   1815
   End
   Begin VB.TextBox txtInsuredName 
      Height          =   285
      Left            =   2160
      TabIndex        =   9
      Top             =   4560
      Width           =   2400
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
Attribute VB_Name = "frmInlandCessionEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_CessionNo As String
Private m_InlandRef As String
Private m_PortOfDischarge As String
Private m_StatusCode As String
Private m_EffectiveDate As String
Private m_CancelledFlag As String
Private m_CreatedBy As String
Private m_TreatyRef As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine recalculates inland cession once the treaty year rolls over
' Changed: 2005-04-15 RKM
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Inland Cession - " & modSession.CurrentUser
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
    If Not ValidateCessionNo() Then Exit Function
    If Not ValidateInlandRef() Then Exit Function
    If Not ValidatePortOfDischarge() Then Exit Function
    If Not ValidateStatusCode() Then Exit Function
    If Not ValidateEffectiveDate() Then Exit Function
    If Not ValidateCancelledFlag() Then Exit Function
    If Not ValidateCreatedBy() Then Exit Function
    If Not ValidateTreatyRef() Then Exit Function
    If Not ValidateRatePct() Then Exit Function
    If Not ValidateInsuredName() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE INLAND_CESSION SET INLAND_REF = '" & Replace(txtInlandRef.Text, "'", "''") & "' WHERE CESSION_NO = '" & m_CessionNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtCessionNo_Change()
    m_Dirty = True
End Sub

Private Sub txtInlandRef_Change()
    m_Dirty = True
End Sub

Private Sub txtPortOfDischarge_Change()
    m_Dirty = True
End Sub

Private Sub cboStatusCode_Change()
    m_Dirty = True
End Sub

Private Sub dtpEffectiveDate_Change()
    m_Dirty = True
End Sub

Private Sub chkCancelledFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedBy_Change()
    m_Dirty = True
End Sub

Private Sub txtTreatyRef_Change()
    m_Dirty = True
End Sub

Private Sub txtRatePct_Change()
    m_Dirty = True
End Sub

Private Sub txtInsuredName_Change()
    m_Dirty = True
End Sub

Private Function ValidateCessionNo() As Boolean
    On Error GoTo ErrHandler
    ValidateCessionNo = False
    If Len(Trim$(txtCessionNo.Text)) = 0 Then
        MsgBox "Cession no is required.", vbExclamation, App.Title
        txtCessionNo.SetFocus
        Exit Function
    End If
    If Len(txtCessionNo.Text) > 12 Then
        MsgBox "Cession no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateCessionNo = True
    Exit Function
ErrHandler:
    LogError "ValidateCessionNo", Err.Number, Err.Description
    ValidateCessionNo = False
End Function

Private Function ValidateInlandRef() As Boolean
    On Error GoTo ErrHandler
    ValidateInlandRef = False
    If Len(Trim$(txtInlandRef.Text)) = 0 Then
        MsgBox "Inland ref is required.", vbExclamation, App.Title
        txtInlandRef.SetFocus
        Exit Function
    End If
    If Len(txtInlandRef.Text) > 10 Then
        MsgBox "Inland ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateInlandRef = True
    Exit Function
ErrHandler:
    LogError "ValidateInlandRef", Err.Number, Err.Description
    ValidateInlandRef = False
End Function

Private Function ValidatePortOfDischarge() As Boolean
    On Error GoTo ErrHandler
    ValidatePortOfDischarge = False
    If Len(Trim$(txtPortOfDischarge.Text)) = 0 Then
        MsgBox "Port of discharge is required.", vbExclamation, App.Title
        txtPortOfDischarge.SetFocus
        Exit Function
    End If
    If Len(txtPortOfDischarge.Text) > 5 Then
        MsgBox "Port of discharge may not exceed 5 characters.", vbExclamation
        Exit Function
    End If
    ValidatePortOfDischarge = True
    Exit Function
ErrHandler:
    LogError "ValidatePortOfDischarge", Err.Number, Err.Description
    ValidatePortOfDischarge = False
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

