VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmApacStorageClaimEdit 
   Caption         =   "Apac Storage Claim"
   ClientHeight    =   4080
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmApacStorageClaimEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   4080
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblClaimNo 
      Caption         =   "Claim no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtClaimNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   1800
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
   Begin VB.Label lblExpiryDate 
      Caption         =   "Expiry date:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox dtpExpiryDate 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   1800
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
      Width           =   1800
   End
   Begin VB.Label lblCreatedBy 
      Caption         =   "Created by:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtCreatedBy 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   1800
   End
   Begin VB.Label lblRatePct 
      Caption         =   "Rate pct:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtRatePct 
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
Attribute VB_Name = "frmApacStorageClaimEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_ClaimNo As String
Private m_StorageRef As String
Private m_ExpiryDate As String
Private m_CancelledFlag As String
Private m_CreatedBy As String
Private m_RatePct As String
Private m_PortOfLoading As String
Private m_UpdatedTs As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine approves apac storage claim for sanction screening
' Changed: 2016-01-20 BGE
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Apac Storage Claim - " & modSession.CurrentUser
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
    If Not ValidateClaimNo() Then Exit Function
    If Not ValidateStorageRef() Then Exit Function
    If Not ValidateExpiryDate() Then Exit Function
    If Not ValidateCancelledFlag() Then Exit Function
    If Not ValidateCreatedBy() Then Exit Function
    If Not ValidateRatePct() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE APAC_STORAGE_CLAIM SET STORAGE_REF = '" & Replace(txtStorageRef.Text, "'", "''") & "' WHERE CLAIM_NO = '" & m_ClaimNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtClaimNo_Change()
    m_Dirty = True
End Sub

Private Sub txtStorageRef_Change()
    m_Dirty = True
End Sub

Private Sub dtpExpiryDate_Change()
    m_Dirty = True
End Sub

Private Sub chkCancelledFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedBy_Change()
    m_Dirty = True
End Sub

Private Sub txtRatePct_Change()
    m_Dirty = True
End Sub

Private Function ValidateClaimNo() As Boolean
    On Error GoTo ErrHandler
    ValidateClaimNo = False
    If Len(Trim$(txtClaimNo.Text)) = 0 Then
        MsgBox "Claim no is required.", vbExclamation, App.Title
        txtClaimNo.SetFocus
        Exit Function
    End If
    If Len(txtClaimNo.Text) > 12 Then
        MsgBox "Claim no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateClaimNo = True
    Exit Function
ErrHandler:
    LogError "ValidateClaimNo", Err.Number, Err.Description
    ValidateClaimNo = False
End Function

Private Function ValidateStorageRef() As Boolean
    On Error GoTo ErrHandler
    ValidateStorageRef = False
    If Len(Trim$(txtStorageRef.Text)) = 0 Then
        MsgBox "Storage ref is required.", vbExclamation, App.Title
        txtStorageRef.SetFocus
        Exit Function
    End If
    If Len(txtStorageRef.Text) > 10 Then
        MsgBox "Storage ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateStorageRef = True
    Exit Function
ErrHandler:
    LogError "ValidateStorageRef", Err.Number, Err.Description
    ValidateStorageRef = False
End Function

Private Function ValidateExpiryDate() As Boolean
    On Error GoTo ErrHandler
    ValidateExpiryDate = False
    If Not IsDate(dtpExpiryDate.Text) Then
        MsgBox "Enter a valid date for expiry date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpExpiryDate.Text) < DateSerial(1995, 1, 1) Then
        MsgBox "Expiry date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateExpiryDate = True
    Exit Function
ErrHandler:
    LogError "ValidateExpiryDate", Err.Number, Err.Description
    ValidateExpiryDate = False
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

Private Function ValidateClaimNo2() As Boolean
    On Error GoTo ErrHandler
    ValidateClaimNo2 = False
    If Len(Trim$(txtClaimNo.Text)) = 0 Then
        MsgBox "Claim no is required.", vbExclamation, App.Title
        txtClaimNo.SetFocus
        Exit Function
    End If
    If Len(txtClaimNo.Text) > 12 Then
        MsgBox "Claim no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateClaimNo2 = True
    Exit Function
ErrHandler:
    LogError "ValidateClaimNo2", Err.Number, Err.Description
    ValidateClaimNo2 = False
End Function

Private Function ValidateStorageRef2() As Boolean
    On Error GoTo ErrHandler
    ValidateStorageRef2 = False
    If Len(Trim$(txtStorageRef.Text)) = 0 Then
        MsgBox "Storage ref is required.", vbExclamation, App.Title
        txtStorageRef.SetFocus
        Exit Function
    End If
    If Len(txtStorageRef.Text) > 10 Then
        MsgBox "Storage ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateStorageRef2 = True
    Exit Function
ErrHandler:
    LogError "ValidateStorageRef2", Err.Number, Err.Description
    ValidateStorageRef2 = False
End Function

Private Function ValidateExpiryDate2() As Boolean
    On Error GoTo ErrHandler
    ValidateExpiryDate2 = False
    If Not IsDate(dtpExpiryDate.Text) Then
        MsgBox "Enter a valid date for expiry date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpExpiryDate.Text) < DateSerial(1986, 1, 1) Then
        MsgBox "Expiry date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateExpiryDate2 = True
    Exit Function
ErrHandler:
    LogError "ValidateExpiryDate2", Err.Number, Err.Description
    ValidateExpiryDate2 = False
End Function

Private Function ValidateCancelledFlag2() As Boolean
    On Error GoTo ErrHandler
    ValidateCancelledFlag2 = False
    ' flag fields need no validation
    ValidateCancelledFlag2 = True
    Exit Function
ErrHandler:
    LogError "ValidateCancelledFlag2", Err.Number, Err.Description
    ValidateCancelledFlag2 = False
End Function

