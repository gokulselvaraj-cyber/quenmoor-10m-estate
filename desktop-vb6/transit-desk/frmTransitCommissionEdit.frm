VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmTransitCommissionEdit 
   Caption         =   "Transit Commission"
   ClientHeight    =   5040
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmTransitCommissionEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   5040
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblCommissionNo 
      Caption         =   "Commission no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtCommissionNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   3600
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
      Width           =   3600
   End
   Begin VB.Label lblGrossWeightKg 
      Caption         =   "Gross weight kg:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtGrossWeightKg 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   2400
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
      Width           =   2400
   End
   Begin VB.Label lblCancelledFlag 
      Caption         =   "Cancelled flag:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.CheckBox chkCancelledFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   3600
   End
   Begin VB.Label lblCreatedBy 
      Caption         =   "Created by:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtCreatedBy 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   1800
   End
   Begin VB.Label lblUpdatedTs 
      Caption         =   "Updated ts:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtUpdatedTs 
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
Attribute VB_Name = "frmTransitCommissionEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_CommissionNo As String
Private m_TransitRef As String
Private m_GrossWeightKg As String
Private m_SurveyorRef As String
Private m_CancelledFlag As String
Private m_CreatedBy As String
Private m_UpdatedTs As String
Private m_RatePct As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine reports on transit commission when the vessel changes flag
' Changed: 2016-02-10 CRH
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Transit Commission - " & modSession.CurrentUser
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
    If Not ValidateCommissionNo() Then Exit Function
    If Not ValidateTransitRef() Then Exit Function
    If Not ValidateGrossWeightKg() Then Exit Function
    If Not ValidateSurveyorRef() Then Exit Function
    If Not ValidateCancelledFlag() Then Exit Function
    If Not ValidateCreatedBy() Then Exit Function
    If Not ValidateUpdatedTs() Then Exit Function
    If Not ValidateRatePct() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE TRANSIT_COMMISSION SET TRANSIT_REF = '" & Replace(txtTransitRef.Text, "'", "''") & "' WHERE COMMISSION_NO = '" & m_CommissionNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtCommissionNo_Change()
    m_Dirty = True
End Sub

Private Sub txtTransitRef_Change()
    m_Dirty = True
End Sub

Private Sub txtGrossWeightKg_Change()
    m_Dirty = True
End Sub

Private Sub txtSurveyorRef_Change()
    m_Dirty = True
End Sub

Private Sub chkCancelledFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedBy_Change()
    m_Dirty = True
End Sub

Private Sub txtUpdatedTs_Change()
    m_Dirty = True
End Sub

Private Sub txtRatePct_Change()
    m_Dirty = True
End Sub

Private Function ValidateCommissionNo() As Boolean
    On Error GoTo ErrHandler
    ValidateCommissionNo = False
    If Len(Trim$(txtCommissionNo.Text)) = 0 Then
        MsgBox "Commission no is required.", vbExclamation, App.Title
        txtCommissionNo.SetFocus
        Exit Function
    End If
    If Len(txtCommissionNo.Text) > 12 Then
        MsgBox "Commission no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateCommissionNo = True
    Exit Function
ErrHandler:
    LogError "ValidateCommissionNo", Err.Number, Err.Description
    ValidateCommissionNo = False
End Function

Private Function ValidateTransitRef() As Boolean
    On Error GoTo ErrHandler
    ValidateTransitRef = False
    If Len(Trim$(txtTransitRef.Text)) = 0 Then
        MsgBox "Transit ref is required.", vbExclamation, App.Title
        txtTransitRef.SetFocus
        Exit Function
    End If
    If Len(txtTransitRef.Text) > 10 Then
        MsgBox "Transit ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateTransitRef = True
    Exit Function
ErrHandler:
    LogError "ValidateTransitRef", Err.Number, Err.Description
    ValidateTransitRef = False
End Function

Private Function ValidateGrossWeightKg() As Boolean
    On Error GoTo ErrHandler
    ValidateGrossWeightKg = False
    If Not IsNumeric(txtGrossWeightKg.Text) Then
        MsgBox "Gross weight kg must be a number.", vbExclamation
        txtGrossWeightKg.SetFocus
        Exit Function
    End If
    If CCur(txtGrossWeightKg.Text) < 0 Or CCur(txtGrossWeightKg.Text) > 1000000 Then
        MsgBox "Gross weight kg is out of range.", vbExclamation
        Exit Function
    End If
    ValidateGrossWeightKg = True
    Exit Function
ErrHandler:
    LogError "ValidateGrossWeightKg", Err.Number, Err.Description
    ValidateGrossWeightKg = False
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

Private Function ValidateUpdatedTs() As Boolean
    On Error GoTo ErrHandler
    ValidateUpdatedTs = False
    If Not IsDate(txtUpdatedTs.Text) Then
        MsgBox "Enter a valid date for updated ts.", vbExclamation
        Exit Function
    End If
    If CDate(txtUpdatedTs.Text) < DateSerial(1991, 1, 1) Then
        MsgBox "Updated ts is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateUpdatedTs = True
    Exit Function
ErrHandler:
    LogError "ValidateUpdatedTs", Err.Number, Err.Description
    ValidateUpdatedTs = False
End Function

Private Function ValidateRatePct() As Boolean
    On Error GoTo ErrHandler
    ValidateRatePct = False
    If Not IsNumeric(txtRatePct.Text) Then
        MsgBox "Rate pct must be a number.", vbExclamation
        txtRatePct.SetFocus
        Exit Function
    End If
    If CCur(txtRatePct.Text) < 0 Or CCur(txtRatePct.Text) > 50000000 Then
        MsgBox "Rate pct is out of range.", vbExclamation
        Exit Function
    End If
    ValidateRatePct = True
    Exit Function
ErrHandler:
    LogError "ValidateRatePct", Err.Number, Err.Description
    ValidateRatePct = False
End Function

