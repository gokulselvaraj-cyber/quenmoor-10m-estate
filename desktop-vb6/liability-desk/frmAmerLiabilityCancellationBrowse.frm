VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmAmerLiabilityCancellationBrowse 
   Caption         =   "Amer Liability Cancellation"
   ClientHeight    =   5040
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   6990
   LinkTopic       =   "frmAmerLiabilityCancellationBrowse"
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
      Width           =   2400
   End
   Begin VB.Label lblLiabilityRef 
      Caption         =   "Liability ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtLiabilityRef 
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
   Begin VB.Label lblSettlementDate 
      Caption         =   "Settlement date:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox dtpSettlementDate 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   3600
   End
   Begin VB.Label lblSurveyorRef 
      Caption         =   "Surveyor ref:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtSurveyorRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   3600
   End
   Begin VB.Label lblPortOfLoading 
      Caption         =   "Port of loading:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtPortOfLoading 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   3600
   End
   Begin VB.Label lblApprovedFlag 
      Caption         =   "Approved flag:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.CheckBox chkApprovedFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   2400
   End
   Begin VB.Label lblPriority 
      Caption         =   "Priority:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.TextBox txtPriority 
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3600
      Width           =   1800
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
Attribute VB_Name = "frmAmerLiabilityCancellationBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_CancellationNo As String
Private m_LiabilityRef As String
Private m_LienFlag As String
Private m_SettlementDate As String
Private m_SurveyorRef As String
Private m_PortOfLoading As String
Private m_ApprovedFlag As String
Private m_Priority As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine allocates amer liability cancellation for sanction screening
' Changed: 2014-11-26 RKM
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Amer Liability Cancellation - " & modSession.CurrentUser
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
    If Not ValidateLiabilityRef() Then Exit Function
    If Not ValidateLienFlag() Then Exit Function
    If Not ValidateSettlementDate() Then Exit Function
    If Not ValidateSurveyorRef() Then Exit Function
    If Not ValidatePortOfLoading() Then Exit Function
    If Not ValidateApprovedFlag() Then Exit Function
    If Not ValidatePriority() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE AMER_LIABILITY_CANCELLATION SET LIABILITY_REF = '" & Replace(txtLiabilityRef.Text, "'", "''") & "' WHERE CANCELLATION_NO = '" & m_CancellationNo & "'"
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

Private Sub txtLiabilityRef_Change()
    m_Dirty = True
End Sub

Private Sub chkLienFlag_Change()
    m_Dirty = True
End Sub

Private Sub dtpSettlementDate_Change()
    m_Dirty = True
End Sub

Private Sub txtSurveyorRef_Change()
    m_Dirty = True
End Sub

Private Sub txtPortOfLoading_Change()
    m_Dirty = True
End Sub

Private Sub chkApprovedFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtPriority_Change()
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

Private Function ValidateLiabilityRef() As Boolean
    On Error GoTo ErrHandler
    ValidateLiabilityRef = False
    If Len(Trim$(txtLiabilityRef.Text)) = 0 Then
        MsgBox "Liability ref is required.", vbExclamation, App.Title
        txtLiabilityRef.SetFocus
        Exit Function
    End If
    If Len(txtLiabilityRef.Text) > 16 Then
        MsgBox "Liability ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateLiabilityRef = True
    Exit Function
ErrHandler:
    LogError "ValidateLiabilityRef", Err.Number, Err.Description
    ValidateLiabilityRef = False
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

Private Function ValidateSettlementDate() As Boolean
    On Error GoTo ErrHandler
    ValidateSettlementDate = False
    If Not IsDate(dtpSettlementDate.Text) Then
        MsgBox "Enter a valid date for settlement date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpSettlementDate.Text) < DateSerial(2002, 1, 1) Then
        MsgBox "Settlement date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateSettlementDate = True
    Exit Function
ErrHandler:
    LogError "ValidateSettlementDate", Err.Number, Err.Description
    ValidateSettlementDate = False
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

Private Function ValidateCancellationNo2() As Boolean
    On Error GoTo ErrHandler
    ValidateCancellationNo2 = False
    If Len(Trim$(txtCancellationNo.Text)) = 0 Then
        MsgBox "Cancellation no is required.", vbExclamation, App.Title
        txtCancellationNo.SetFocus
        Exit Function
    End If
    If Len(txtCancellationNo.Text) > 12 Then
        MsgBox "Cancellation no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateCancellationNo2 = True
    Exit Function
ErrHandler:
    LogError "ValidateCancellationNo2", Err.Number, Err.Description
    ValidateCancellationNo2 = False
End Function

