VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmAmerMarineReconciliationBrowse 
   Caption         =   "Amer Marine Reconciliation"
   ClientHeight    =   5520
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   6990
   LinkTopic       =   "frmAmerMarineReconciliationBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   5520
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblReconciliationNo 
      Caption         =   "Reconciliation no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtReconciliationNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   3600
   End
   Begin VB.Label lblMarineRef 
      Caption         =   "Marine ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtMarineRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   3600
   End
   Begin VB.Label lblEffectiveDate 
      Caption         =   "Effective date:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox dtpEffectiveDate 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   3600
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
      Width           =   3600
   End
   Begin VB.Label lblContainerCount 
      Caption         =   "Container count:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtContainerCount 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   2400
   End
   Begin VB.Label lblDeductibleAmount 
      Caption         =   "Deductible amount:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtDeductibleAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   2400
   End
   Begin VB.Label lblCargoClass 
      Caption         =   "Cargo class:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.ComboBox cboCargoClass 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   3600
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
   Begin VB.Label lblSurveyorRef 
      Caption         =   "Surveyor ref:"
      Height          =   255
      Left            =   240
      Top             =   4080
      Width           =   1815
   End
   Begin VB.TextBox txtSurveyorRef 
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
Attribute VB_Name = "frmAmerMarineReconciliationBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_ReconciliationNo As String
Private m_MarineRef As String
Private m_EffectiveDate As String
Private m_CancelledFlag As String
Private m_ContainerCount As String
Private m_DeductibleAmount As String
Private m_CargoClass As String
Private m_ApprovedFlag As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine archives amer marine reconciliation for the quarter-end accrual
' Changed: 2021-02-02 AJS
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Amer Marine Reconciliation - " & modSession.CurrentUser
    FillCodeList cboCargoClass, "CARGO_CLASS"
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
    If Not ValidateReconciliationNo() Then Exit Function
    If Not ValidateMarineRef() Then Exit Function
    If Not ValidateEffectiveDate() Then Exit Function
    If Not ValidateCancelledFlag() Then Exit Function
    If Not ValidateContainerCount() Then Exit Function
    If Not ValidateDeductibleAmount() Then Exit Function
    If Not ValidateCargoClass() Then Exit Function
    If Not ValidateApprovedFlag() Then Exit Function
    If Not ValidateSurveyorRef() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE AMER_MARINE_RECONCILIATION SET MARINE_REF = '" & Replace(txtMarineRef.Text, "'", "''") & "' WHERE RECONCILIATION_NO = '" & m_ReconciliationNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtReconciliationNo_Change()
    m_Dirty = True
End Sub

Private Sub txtMarineRef_Change()
    m_Dirty = True
End Sub

Private Sub dtpEffectiveDate_Change()
    m_Dirty = True
End Sub

Private Sub chkCancelledFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtContainerCount_Change()
    m_Dirty = True
End Sub

Private Sub txtDeductibleAmount_Change()
    m_Dirty = True
End Sub

Private Sub cboCargoClass_Change()
    m_Dirty = True
End Sub

Private Sub chkApprovedFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtSurveyorRef_Change()
    m_Dirty = True
End Sub

Private Function ValidateReconciliationNo() As Boolean
    On Error GoTo ErrHandler
    ValidateReconciliationNo = False
    If Len(Trim$(txtReconciliationNo.Text)) = 0 Then
        MsgBox "Reconciliation no is required.", vbExclamation, App.Title
        txtReconciliationNo.SetFocus
        Exit Function
    End If
    If Len(txtReconciliationNo.Text) > 12 Then
        MsgBox "Reconciliation no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateReconciliationNo = True
    Exit Function
ErrHandler:
    LogError "ValidateReconciliationNo", Err.Number, Err.Description
    ValidateReconciliationNo = False
End Function

Private Function ValidateMarineRef() As Boolean
    On Error GoTo ErrHandler
    ValidateMarineRef = False
    If Len(Trim$(txtMarineRef.Text)) = 0 Then
        MsgBox "Marine ref is required.", vbExclamation, App.Title
        txtMarineRef.SetFocus
        Exit Function
    End If
    If Len(txtMarineRef.Text) > 12 Then
        MsgBox "Marine ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateMarineRef = True
    Exit Function
ErrHandler:
    LogError "ValidateMarineRef", Err.Number, Err.Description
    ValidateMarineRef = False
End Function

Private Function ValidateEffectiveDate() As Boolean
    On Error GoTo ErrHandler
    ValidateEffectiveDate = False
    If Not IsDate(dtpEffectiveDate.Text) Then
        MsgBox "Enter a valid date for effective date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpEffectiveDate.Text) < DateSerial(1997, 1, 1) Then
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

Private Function ValidateContainerCount() As Boolean
    On Error GoTo ErrHandler
    ValidateContainerCount = False
    If Not IsNumeric(txtContainerCount.Text) Then
        MsgBox "Container count must be a number.", vbExclamation
        txtContainerCount.SetFocus
        Exit Function
    End If
    If CCur(txtContainerCount.Text) < 0 Or CCur(txtContainerCount.Text) > 99999 Then
        MsgBox "Container count is out of range.", vbExclamation
        Exit Function
    End If
    ValidateContainerCount = True
    Exit Function
ErrHandler:
    LogError "ValidateContainerCount", Err.Number, Err.Description
    ValidateContainerCount = False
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

Private Function ValidateCargoClass() As Boolean
    On Error GoTo ErrHandler
    ValidateCargoClass = False
    If Len(Trim$(cboCargoClass.Text)) = 0 Then
        MsgBox "Cargo class is required.", vbExclamation, App.Title
        cboCargoClass.SetFocus
        Exit Function
    End If
    If Len(cboCargoClass.Text) > 4 Then
        MsgBox "Cargo class may not exceed 4 characters.", vbExclamation
        Exit Function
    End If
    ValidateCargoClass = True
    Exit Function
ErrHandler:
    LogError "ValidateCargoClass", Err.Number, Err.Description
    ValidateCargoClass = False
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

