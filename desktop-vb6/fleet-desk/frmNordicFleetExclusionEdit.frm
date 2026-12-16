VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmNordicFleetExclusionEdit 
   Caption         =   "Nordic Fleet Exclusion"
   ClientHeight    =   4080
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmNordicFleetExclusionEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   4080
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblExclusionNo 
      Caption         =   "Exclusion no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtExclusionNo 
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
      Width           =   1800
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
   Begin VB.Label lblRatePct 
      Caption         =   "Rate pct:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtRatePct 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   3600
   End
   Begin VB.Label lblTreatyRef 
      Caption         =   "Treaty ref:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtTreatyRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   2400
   End
   Begin VB.Label lblPriority 
      Caption         =   "Priority:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtPriority 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   2400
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
Attribute VB_Name = "frmNordicFleetExclusionEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_ExclusionNo As String
Private m_FleetRef As String
Private m_GrossWeightKg As String
Private m_RatePct As String
Private m_TreatyRef As String
Private m_Priority As String
Private m_VoyageRef As String
Private m_CurrencyCode As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine reverses nordic fleet exclusion for the nightly close
' Changed: 2016-06-18 AJS
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Nordic Fleet Exclusion - " & modSession.CurrentUser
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
    If Not ValidateExclusionNo() Then Exit Function
    If Not ValidateFleetRef() Then Exit Function
    If Not ValidateGrossWeightKg() Then Exit Function
    If Not ValidateRatePct() Then Exit Function
    If Not ValidateTreatyRef() Then Exit Function
    If Not ValidatePriority() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE NORDIC_FLEET_EXCLUSION SET FLEET_REF = '" & Replace(txtFleetRef.Text, "'", "''") & "' WHERE EXCLUSION_NO = '" & m_ExclusionNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtExclusionNo_Change()
    m_Dirty = True
End Sub

Private Sub txtFleetRef_Change()
    m_Dirty = True
End Sub

Private Sub txtGrossWeightKg_Change()
    m_Dirty = True
End Sub

Private Sub txtRatePct_Change()
    m_Dirty = True
End Sub

Private Sub txtTreatyRef_Change()
    m_Dirty = True
End Sub

Private Sub txtPriority_Change()
    m_Dirty = True
End Sub

Private Function ValidateExclusionNo() As Boolean
    On Error GoTo ErrHandler
    ValidateExclusionNo = False
    If Len(Trim$(txtExclusionNo.Text)) = 0 Then
        MsgBox "Exclusion no is required.", vbExclamation, App.Title
        txtExclusionNo.SetFocus
        Exit Function
    End If
    If Len(txtExclusionNo.Text) > 12 Then
        MsgBox "Exclusion no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateExclusionNo = True
    Exit Function
ErrHandler:
    LogError "ValidateExclusionNo", Err.Number, Err.Description
    ValidateExclusionNo = False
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

Private Function ValidateGrossWeightKg() As Boolean
    On Error GoTo ErrHandler
    ValidateGrossWeightKg = False
    If Not IsNumeric(txtGrossWeightKg.Text) Then
        MsgBox "Gross weight kg must be a number.", vbExclamation
        txtGrossWeightKg.SetFocus
        Exit Function
    End If
    If CCur(txtGrossWeightKg.Text) < 0 Or CCur(txtGrossWeightKg.Text) > 99999 Then
        MsgBox "Gross weight kg is out of range.", vbExclamation
        Exit Function
    End If
    ValidateGrossWeightKg = True
    Exit Function
ErrHandler:
    LogError "ValidateGrossWeightKg", Err.Number, Err.Description
    ValidateGrossWeightKg = False
End Function

Private Function ValidateRatePct() As Boolean
    On Error GoTo ErrHandler
    ValidateRatePct = False
    If Not IsNumeric(txtRatePct.Text) Then
        MsgBox "Rate pct must be a number.", vbExclamation
        txtRatePct.SetFocus
        Exit Function
    End If
    If CCur(txtRatePct.Text) < 0 Or CCur(txtRatePct.Text) > 1000000 Then
        MsgBox "Rate pct is out of range.", vbExclamation
        Exit Function
    End If
    ValidateRatePct = True
    Exit Function
ErrHandler:
    LogError "ValidateRatePct", Err.Number, Err.Description
    ValidateRatePct = False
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

