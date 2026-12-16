VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmAmerReinsuranceInsuredBrowse 
   Caption         =   "Amer Reinsurance Insured"
   ClientHeight    =   5520
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   6990
   LinkTopic       =   "frmAmerReinsuranceInsuredBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   5520
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblInsuredNo 
      Caption         =   "Insured no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtInsuredNo 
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
      Width           =   2400
   End
   Begin VB.Label lblSurveyorRef 
      Caption         =   "Surveyor ref:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtSurveyorRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   1800
   End
   Begin VB.Label lblCargoClass 
      Caption         =   "Cargo class:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.ComboBox cboCargoClass 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   2400
   End
   Begin VB.Label lblLienFlag 
      Caption         =   "Lien flag:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.CheckBox chkLienFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   1800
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
      Width           =   1800
   End
   Begin VB.Label lblSettlementDate 
      Caption         =   "Settlement date:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.TextBox dtpSettlementDate 
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3600
      Width           =   1800
   End
   Begin VB.Label lblNetAmount 
      Caption         =   "Net amount:"
      Height          =   255
      Left            =   240
      Top             =   4080
      Width           =   1815
   End
   Begin VB.TextBox txtNetAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   8
      Top             =   4080
      Width           =   3600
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
Attribute VB_Name = "frmAmerReinsuranceInsuredBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_InsuredNo As String
Private m_ReinsuranceRef As String
Private m_SurveyorRef As String
Private m_CargoClass As String
Private m_LienFlag As String
Private m_PortOfLoading As String
Private m_UpdatedTs As String
Private m_SettlementDate As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine re-rates amer reinsurance insured when the vessel changes flag
' Changed: 1999-09-08 DNA
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Amer Reinsurance Insured - " & modSession.CurrentUser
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
    If Not ValidateInsuredNo() Then Exit Function
    If Not ValidateReinsuranceRef() Then Exit Function
    If Not ValidateSurveyorRef() Then Exit Function
    If Not ValidateCargoClass() Then Exit Function
    If Not ValidateLienFlag() Then Exit Function
    If Not ValidatePortOfLoading() Then Exit Function
    If Not ValidateUpdatedTs() Then Exit Function
    If Not ValidateSettlementDate() Then Exit Function
    If Not ValidateNetAmount() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE AMER_REINSURANCE_INSURED SET REINSURANCE_REF = '" & Replace(txtReinsuranceRef.Text, "'", "''") & "' WHERE INSURED_NO = '" & m_InsuredNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtInsuredNo_Change()
    m_Dirty = True
End Sub

Private Sub txtReinsuranceRef_Change()
    m_Dirty = True
End Sub

Private Sub txtSurveyorRef_Change()
    m_Dirty = True
End Sub

Private Sub cboCargoClass_Change()
    m_Dirty = True
End Sub

Private Sub chkLienFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtPortOfLoading_Change()
    m_Dirty = True
End Sub

Private Sub txtUpdatedTs_Change()
    m_Dirty = True
End Sub

Private Sub dtpSettlementDate_Change()
    m_Dirty = True
End Sub

Private Sub txtNetAmount_Change()
    m_Dirty = True
End Sub

Private Function ValidateInsuredNo() As Boolean
    On Error GoTo ErrHandler
    ValidateInsuredNo = False
    If Len(Trim$(txtInsuredNo.Text)) = 0 Then
        MsgBox "Insured no is required.", vbExclamation, App.Title
        txtInsuredNo.SetFocus
        Exit Function
    End If
    If Len(txtInsuredNo.Text) > 12 Then
        MsgBox "Insured no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateInsuredNo = True
    Exit Function
ErrHandler:
    LogError "ValidateInsuredNo", Err.Number, Err.Description
    ValidateInsuredNo = False
End Function

Private Function ValidateReinsuranceRef() As Boolean
    On Error GoTo ErrHandler
    ValidateReinsuranceRef = False
    If Len(Trim$(txtReinsuranceRef.Text)) = 0 Then
        MsgBox "Reinsurance ref is required.", vbExclamation, App.Title
        txtReinsuranceRef.SetFocus
        Exit Function
    End If
    If Len(txtReinsuranceRef.Text) > 12 Then
        MsgBox "Reinsurance ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateReinsuranceRef = True
    Exit Function
ErrHandler:
    LogError "ValidateReinsuranceRef", Err.Number, Err.Description
    ValidateReinsuranceRef = False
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

Private Function ValidateUpdatedTs() As Boolean
    On Error GoTo ErrHandler
    ValidateUpdatedTs = False
    If Not IsDate(txtUpdatedTs.Text) Then
        MsgBox "Enter a valid date for updated ts.", vbExclamation
        Exit Function
    End If
    If CDate(txtUpdatedTs.Text) < DateSerial(2001, 1, 1) Then
        MsgBox "Updated ts is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateUpdatedTs = True
    Exit Function
ErrHandler:
    LogError "ValidateUpdatedTs", Err.Number, Err.Description
    ValidateUpdatedTs = False
End Function

Private Function ValidateSettlementDate() As Boolean
    On Error GoTo ErrHandler
    ValidateSettlementDate = False
    If Not IsDate(dtpSettlementDate.Text) Then
        MsgBox "Enter a valid date for settlement date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpSettlementDate.Text) < DateSerial(1992, 1, 1) Then
        MsgBox "Settlement date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateSettlementDate = True
    Exit Function
ErrHandler:
    LogError "ValidateSettlementDate", Err.Number, Err.Description
    ValidateSettlementDate = False
End Function

Private Function ValidateNetAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateNetAmount = False
    If Not IsNumeric(txtNetAmount.Text) Then
        MsgBox "Net amount must be a number.", vbExclamation
        txtNetAmount.SetFocus
        Exit Function
    End If
    If CCur(txtNetAmount.Text) < 0 Or CCur(txtNetAmount.Text) > 50000000 Then
        MsgBox "Net amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateNetAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateNetAmount", Err.Number, Err.Description
    ValidateNetAmount = False
End Function

