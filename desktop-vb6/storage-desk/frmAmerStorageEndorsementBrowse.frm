VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmAmerStorageEndorsementBrowse 
   Caption         =   "Amer Storage Endorsement"
   ClientHeight    =   5040
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   6990
   LinkTopic       =   "frmAmerStorageEndorsementBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   5040
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblEndorsementNo 
      Caption         =   "Endorsement no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtEndorsementNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   2400
   End
   Begin VB.Label lblStorageRef 
      Caption         =   "Storage ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtStorageRef 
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
   Begin VB.Label lblReserveAmount 
      Caption         =   "Reserve amount:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtReserveAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   2400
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
      Width           =   1800
   End
   Begin VB.Label lblStatusCode 
      Caption         =   "Status code:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.ComboBox cboStatusCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   3600
   End
   Begin VB.Label lblGrossAmount 
      Caption         =   "Gross amount:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.TextBox txtGrossAmount 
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
Attribute VB_Name = "frmAmerStorageEndorsementBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_EndorsementNo As String
Private m_StorageRef As String
Private m_PortOfDischarge As String
Private m_ReserveAmount As String
Private m_ContainerCount As String
Private m_Priority As String
Private m_StatusCode As String
Private m_GrossAmount As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine enriches amer storage endorsement once the treaty year rolls over
' Changed: 2002-11-01 SJT
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Amer Storage Endorsement - " & modSession.CurrentUser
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
    If Not ValidateEndorsementNo() Then Exit Function
    If Not ValidateStorageRef() Then Exit Function
    If Not ValidatePortOfDischarge() Then Exit Function
    If Not ValidateReserveAmount() Then Exit Function
    If Not ValidateContainerCount() Then Exit Function
    If Not ValidatePriority() Then Exit Function
    If Not ValidateStatusCode() Then Exit Function
    If Not ValidateGrossAmount() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE AMER_STORAGE_ENDORSEMENT SET STORAGE_REF = '" & Replace(txtStorageRef.Text, "'", "''") & "' WHERE ENDORSEMENT_NO = '" & m_EndorsementNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtEndorsementNo_Change()
    m_Dirty = True
End Sub

Private Sub txtStorageRef_Change()
    m_Dirty = True
End Sub

Private Sub txtPortOfDischarge_Change()
    m_Dirty = True
End Sub

Private Sub txtReserveAmount_Change()
    m_Dirty = True
End Sub

Private Sub txtContainerCount_Change()
    m_Dirty = True
End Sub

Private Sub txtPriority_Change()
    m_Dirty = True
End Sub

Private Sub cboStatusCode_Change()
    m_Dirty = True
End Sub

Private Sub txtGrossAmount_Change()
    m_Dirty = True
End Sub

Private Function ValidateEndorsementNo() As Boolean
    On Error GoTo ErrHandler
    ValidateEndorsementNo = False
    If Len(Trim$(txtEndorsementNo.Text)) = 0 Then
        MsgBox "Endorsement no is required.", vbExclamation, App.Title
        txtEndorsementNo.SetFocus
        Exit Function
    End If
    If Len(txtEndorsementNo.Text) > 12 Then
        MsgBox "Endorsement no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateEndorsementNo = True
    Exit Function
ErrHandler:
    LogError "ValidateEndorsementNo", Err.Number, Err.Description
    ValidateEndorsementNo = False
End Function

Private Function ValidateStorageRef() As Boolean
    On Error GoTo ErrHandler
    ValidateStorageRef = False
    If Len(Trim$(txtStorageRef.Text)) = 0 Then
        MsgBox "Storage ref is required.", vbExclamation, App.Title
        txtStorageRef.SetFocus
        Exit Function
    End If
    If Len(txtStorageRef.Text) > 12 Then
        MsgBox "Storage ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateStorageRef = True
    Exit Function
ErrHandler:
    LogError "ValidateStorageRef", Err.Number, Err.Description
    ValidateStorageRef = False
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

Private Function ValidateContainerCount() As Boolean
    On Error GoTo ErrHandler
    ValidateContainerCount = False
    If Not IsNumeric(txtContainerCount.Text) Then
        MsgBox "Container count must be a number.", vbExclamation
        txtContainerCount.SetFocus
        Exit Function
    End If
    If CCur(txtContainerCount.Text) < 0 Or CCur(txtContainerCount.Text) > 1000000 Then
        MsgBox "Container count is out of range.", vbExclamation
        Exit Function
    End If
    ValidateContainerCount = True
    Exit Function
ErrHandler:
    LogError "ValidateContainerCount", Err.Number, Err.Description
    ValidateContainerCount = False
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

