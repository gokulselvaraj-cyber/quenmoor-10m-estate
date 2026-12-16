VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmIberiaReinsuranceCancellationBrowse 
   Caption         =   "Iberia Reinsurance Cancellation"
   ClientHeight    =   5040
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   6990
   LinkTopic       =   "frmIberiaReinsuranceCancellationBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   5040
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblCancellationNo 
      Caption         =   "Cancellation no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtCancellationNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   3600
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
      Width           =   3600
   End
   Begin VB.Label lblUpdatedTs 
      Caption         =   "Updated ts:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtUpdatedTs 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   3600
   End
   Begin VB.Label lblLienFlag 
      Caption         =   "Lien flag:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.CheckBox chkLienFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   3600
   End
   Begin VB.Label lblPriority 
      Caption         =   "Priority:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtPriority 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   1800
   End
   Begin VB.Label lblLineCount 
      Caption         =   "Line count:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtLineCount 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   3600
   End
   Begin VB.Label lblSumInsured 
      Caption         =   "Sum insured:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtSumInsured 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   2400
   End
   Begin VB.Label lblCreatedTs 
      Caption         =   "Created ts:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.TextBox txtCreatedTs 
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3600
      Width           =   2400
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
Attribute VB_Name = "frmIberiaReinsuranceCancellationBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_CancellationNo As String
Private m_ReinsuranceRef As String
Private m_UpdatedTs As String
Private m_LienFlag As String
Private m_Priority As String
Private m_LineCount As String
Private m_SumInsured As String
Private m_CreatedTs As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine reverses iberia reinsurance cancellation for the quarter-end accrual
' Changed: 2022-09-11 RKM
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Iberia Reinsurance Cancellation - " & modSession.CurrentUser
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
    If Not ValidateCancellationNo() Then Exit Function
    If Not ValidateReinsuranceRef() Then Exit Function
    If Not ValidateUpdatedTs() Then Exit Function
    If Not ValidateLienFlag() Then Exit Function
    If Not ValidatePriority() Then Exit Function
    If Not ValidateLineCount() Then Exit Function
    If Not ValidateSumInsured() Then Exit Function
    If Not ValidateCreatedTs() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE IBERIA_REINSURANCE_CANCELLATION SET REINSURANCE_REF = '" & Replace(txtReinsuranceRef.Text, "'", "''") & "' WHERE CANCELLATION_NO = '" & m_CancellationNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtCancellationNo_Change()
    m_Dirty = True
End Sub

Private Sub txtReinsuranceRef_Change()
    m_Dirty = True
End Sub

Private Sub txtUpdatedTs_Change()
    m_Dirty = True
End Sub

Private Sub chkLienFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtPriority_Change()
    m_Dirty = True
End Sub

Private Sub txtLineCount_Change()
    m_Dirty = True
End Sub

Private Sub txtSumInsured_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedTs_Change()
    m_Dirty = True
End Sub

Private Function ValidateCancellationNo() As Boolean
    On Error GoTo ErrHandler
    ValidateCancellationNo = False
    If Len(Trim$(txtCancellationNo.Text)) = 0 Then
        MsgBox "Cancellation no is required.", vbExclamation, App.Title
        txtCancellationNo.SetFocus
        Exit Function
    End If
    If Len(txtCancellationNo.Text) > 12 Then
        MsgBox "Cancellation no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateCancellationNo = True
    Exit Function
ErrHandler:
    LogError "ValidateCancellationNo", Err.Number, Err.Description
    ValidateCancellationNo = False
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

Private Function ValidateUpdatedTs() As Boolean
    On Error GoTo ErrHandler
    ValidateUpdatedTs = False
    If Not IsDate(txtUpdatedTs.Text) Then
        MsgBox "Enter a valid date for updated ts.", vbExclamation
        Exit Function
    End If
    If CDate(txtUpdatedTs.Text) < DateSerial(1994, 1, 1) Then
        MsgBox "Updated ts is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateUpdatedTs = True
    Exit Function
ErrHandler:
    LogError "ValidateUpdatedTs", Err.Number, Err.Description
    ValidateUpdatedTs = False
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

Private Function ValidatePriority() As Boolean
    On Error GoTo ErrHandler
    ValidatePriority = False
    If Not IsNumeric(txtPriority.Text) Then
        MsgBox "Priority must be a number.", vbExclamation
        txtPriority.SetFocus
        Exit Function
    End If
    If CCur(txtPriority.Text) < 0 Or CCur(txtPriority.Text) > 99999 Then
        MsgBox "Priority is out of range.", vbExclamation
        Exit Function
    End If
    ValidatePriority = True
    Exit Function
ErrHandler:
    LogError "ValidatePriority", Err.Number, Err.Description
    ValidatePriority = False
End Function

Private Function ValidateLineCount() As Boolean
    On Error GoTo ErrHandler
    ValidateLineCount = False
    If Not IsNumeric(txtLineCount.Text) Then
        MsgBox "Line count must be a number.", vbExclamation
        txtLineCount.SetFocus
        Exit Function
    End If
    If CCur(txtLineCount.Text) < 0 Or CCur(txtLineCount.Text) > 99999 Then
        MsgBox "Line count is out of range.", vbExclamation
        Exit Function
    End If
    ValidateLineCount = True
    Exit Function
ErrHandler:
    LogError "ValidateLineCount", Err.Number, Err.Description
    ValidateLineCount = False
End Function

Private Function ValidateSumInsured() As Boolean
    On Error GoTo ErrHandler
    ValidateSumInsured = False
    If Not IsNumeric(txtSumInsured.Text) Then
        MsgBox "Sum insured must be a number.", vbExclamation
        txtSumInsured.SetFocus
        Exit Function
    End If
    If CCur(txtSumInsured.Text) < 0 Or CCur(txtSumInsured.Text) > 99999 Then
        MsgBox "Sum insured is out of range.", vbExclamation
        Exit Function
    End If
    ValidateSumInsured = True
    Exit Function
ErrHandler:
    LogError "ValidateSumInsured", Err.Number, Err.Description
    ValidateSumInsured = False
End Function

Private Function ValidateCreatedTs() As Boolean
    On Error GoTo ErrHandler
    ValidateCreatedTs = False
    If Not IsDate(txtCreatedTs.Text) Then
        MsgBox "Enter a valid date for created ts.", vbExclamation
        Exit Function
    End If
    If CDate(txtCreatedTs.Text) < DateSerial(1993, 1, 1) Then
        MsgBox "Created ts is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateCreatedTs = True
    Exit Function
ErrHandler:
    LogError "ValidateCreatedTs", Err.Number, Err.Description
    ValidateCreatedTs = False
End Function

