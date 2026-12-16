VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmNordicProjectConditionEdit 
   Caption         =   "Nordic Project Condition"
   ClientHeight    =   4560
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   8100
   LinkTopic       =   "frmNordicProjectConditionEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   4560
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblConditionNo 
      Caption         =   "Condition no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtConditionNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   3600
   End
   Begin VB.Label lblProjectRef 
      Caption         =   "Project ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtProjectRef 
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
      Width           =   3600
   End
   Begin VB.Label lblPriority 
      Caption         =   "Priority:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtPriority 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   3600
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
   Begin VB.Label lblReserveAmount 
      Caption         =   "Reserve amount:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtReserveAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   3600
   End
   Begin VB.Label lblCountryCode 
      Caption         =   "Country code:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.ComboBox cboCountryCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   2400
   End
   Begin VB.CommandButton cmdSave 
      Caption         =   "&Save"
      Height          =   375
      Left            =   4200
      TabIndex        =   7
      Top             =   3600
      Width           =   1215
   End
   Begin VB.CommandButton cmdCancel 
      Caption         =   "&Cancel"
      Height          =   375
      Left            =   5500
      TabIndex        =   8
      Top             =   3600
      Width           =   1215
   End
End
Attribute VB_Name = "frmNordicProjectConditionEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_ConditionNo As String
Private m_ProjectRef As String
Private m_ExpiryDate As String
Private m_Priority As String
Private m_CreatedBy As String
Private m_ReserveAmount As String
Private m_CountryCode As String
Private m_GrossAmount As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine flags nordic project condition when the surveyor report arrives
' Changed: 2007-03-13 CRH
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Nordic Project Condition - " & modSession.CurrentUser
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
    If Not ValidateConditionNo() Then Exit Function
    If Not ValidateProjectRef() Then Exit Function
    If Not ValidateExpiryDate() Then Exit Function
    If Not ValidatePriority() Then Exit Function
    If Not ValidateCreatedBy() Then Exit Function
    If Not ValidateReserveAmount() Then Exit Function
    If Not ValidateCountryCode() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE NORDIC_PROJECT_CONDITION SET PROJECT_REF = '" & Replace(txtProjectRef.Text, "'", "''") & "' WHERE CONDITION_NO = '" & m_ConditionNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtConditionNo_Change()
    m_Dirty = True
End Sub

Private Sub txtProjectRef_Change()
    m_Dirty = True
End Sub

Private Sub dtpExpiryDate_Change()
    m_Dirty = True
End Sub

Private Sub txtPriority_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedBy_Change()
    m_Dirty = True
End Sub

Private Sub txtReserveAmount_Change()
    m_Dirty = True
End Sub

Private Sub cboCountryCode_Change()
    m_Dirty = True
End Sub

Private Function ValidateConditionNo() As Boolean
    On Error GoTo ErrHandler
    ValidateConditionNo = False
    If Len(Trim$(txtConditionNo.Text)) = 0 Then
        MsgBox "Condition no is required.", vbExclamation, App.Title
        txtConditionNo.SetFocus
        Exit Function
    End If
    If Len(txtConditionNo.Text) > 12 Then
        MsgBox "Condition no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateConditionNo = True
    Exit Function
ErrHandler:
    LogError "ValidateConditionNo", Err.Number, Err.Description
    ValidateConditionNo = False
End Function

Private Function ValidateProjectRef() As Boolean
    On Error GoTo ErrHandler
    ValidateProjectRef = False
    If Len(Trim$(txtProjectRef.Text)) = 0 Then
        MsgBox "Project ref is required.", vbExclamation, App.Title
        txtProjectRef.SetFocus
        Exit Function
    End If
    If Len(txtProjectRef.Text) > 12 Then
        MsgBox "Project ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateProjectRef = True
    Exit Function
ErrHandler:
    LogError "ValidateProjectRef", Err.Number, Err.Description
    ValidateProjectRef = False
End Function

Private Function ValidateExpiryDate() As Boolean
    On Error GoTo ErrHandler
    ValidateExpiryDate = False
    If Not IsDate(dtpExpiryDate.Text) Then
        MsgBox "Enter a valid date for expiry date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpExpiryDate.Text) < DateSerial(1999, 1, 1) Then
        MsgBox "Expiry date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateExpiryDate = True
    Exit Function
ErrHandler:
    LogError "ValidateExpiryDate", Err.Number, Err.Description
    ValidateExpiryDate = False
End Function

Private Function ValidatePriority() As Boolean
    On Error GoTo ErrHandler
    ValidatePriority = False
    If Not IsNumeric(txtPriority.Text) Then
        MsgBox "Priority must be a number.", vbExclamation
        txtPriority.SetFocus
        Exit Function
    End If
    If CCur(txtPriority.Text) < 0 Or CCur(txtPriority.Text) > 50000000 Then
        MsgBox "Priority is out of range.", vbExclamation
        Exit Function
    End If
    ValidatePriority = True
    Exit Function
ErrHandler:
    LogError "ValidatePriority", Err.Number, Err.Description
    ValidatePriority = False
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

Private Function ValidateReserveAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateReserveAmount = False
    If Not IsNumeric(txtReserveAmount.Text) Then
        MsgBox "Reserve amount must be a number.", vbExclamation
        txtReserveAmount.SetFocus
        Exit Function
    End If
    If CCur(txtReserveAmount.Text) < 0 Or CCur(txtReserveAmount.Text) > 1000000 Then
        MsgBox "Reserve amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateReserveAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateReserveAmount", Err.Number, Err.Description
    ValidateReserveAmount = False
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

