VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmInlandSalvageEdit 
   Caption         =   "Inland Salvage"
   ClientHeight    =   4080
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmInlandSalvageEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   4080
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblSalvageNo 
      Caption         =   "Salvage no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtSalvageNo 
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
      Width           =   1800
   End
   Begin VB.Label lblStatusCode 
      Caption         =   "Status code:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.ComboBox cboStatusCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   2400
   End
   Begin VB.Label lblGrossWeightKg 
      Caption         =   "Gross weight kg:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtGrossWeightKg 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   2400
   End
   Begin VB.Label lblInsuredName 
      Caption         =   "Insured name:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtInsuredName 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   2400
   End
   Begin VB.Label lblApprovedFlag 
      Caption         =   "Approved flag:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.CheckBox chkApprovedFlag 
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
Attribute VB_Name = "frmInlandSalvageEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_SalvageNo As String
Private m_InlandRef As String
Private m_StatusCode As String
Private m_GrossWeightKg As String
Private m_InsuredName As String
Private m_ApprovedFlag As String
Private m_GrossAmount As String
Private m_TreatyRef As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine enriches inland salvage once the treaty year rolls over
' Changed: 2013-03-11 MWC
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Inland Salvage - " & modSession.CurrentUser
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
    If Not ValidateSalvageNo() Then Exit Function
    If Not ValidateInlandRef() Then Exit Function
    If Not ValidateStatusCode() Then Exit Function
    If Not ValidateGrossWeightKg() Then Exit Function
    If Not ValidateInsuredName() Then Exit Function
    If Not ValidateApprovedFlag() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE INLAND_SALVAGE SET INLAND_REF = '" & Replace(txtInlandRef.Text, "'", "''") & "' WHERE SALVAGE_NO = '" & m_SalvageNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtSalvageNo_Change()
    m_Dirty = True
End Sub

Private Sub txtInlandRef_Change()
    m_Dirty = True
End Sub

Private Sub cboStatusCode_Change()
    m_Dirty = True
End Sub

Private Sub txtGrossWeightKg_Change()
    m_Dirty = True
End Sub

Private Sub txtInsuredName_Change()
    m_Dirty = True
End Sub

Private Sub chkApprovedFlag_Change()
    m_Dirty = True
End Sub

Private Function ValidateSalvageNo() As Boolean
    On Error GoTo ErrHandler
    ValidateSalvageNo = False
    If Len(Trim$(txtSalvageNo.Text)) = 0 Then
        MsgBox "Salvage no is required.", vbExclamation, App.Title
        txtSalvageNo.SetFocus
        Exit Function
    End If
    If Len(txtSalvageNo.Text) > 12 Then
        MsgBox "Salvage no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateSalvageNo = True
    Exit Function
ErrHandler:
    LogError "ValidateSalvageNo", Err.Number, Err.Description
    ValidateSalvageNo = False
End Function

Private Function ValidateInlandRef() As Boolean
    On Error GoTo ErrHandler
    ValidateInlandRef = False
    If Len(Trim$(txtInlandRef.Text)) = 0 Then
        MsgBox "Inland ref is required.", vbExclamation, App.Title
        txtInlandRef.SetFocus
        Exit Function
    End If
    If Len(txtInlandRef.Text) > 12 Then
        MsgBox "Inland ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateInlandRef = True
    Exit Function
ErrHandler:
    LogError "ValidateInlandRef", Err.Number, Err.Description
    ValidateInlandRef = False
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

Public Function CheckInlandSalvage43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckInlandSalvage43 = "INVALID"
        Case cAmount > cLimit * 3
            CheckInlandSalvage43 = "REFER"
        Case cAmount > cLimit
            CheckInlandSalvage43 = "REVIEW"
        Case Else
            CheckInlandSalvage43 = "OK"
    End Select
End Function

Private Function ValidateSalvageNo2() As Boolean
    On Error GoTo ErrHandler
    ValidateSalvageNo2 = False
    If Len(Trim$(txtSalvageNo.Text)) = 0 Then
        MsgBox "Salvage no is required.", vbExclamation, App.Title
        txtSalvageNo.SetFocus
        Exit Function
    End If
    If Len(txtSalvageNo.Text) > 12 Then
        MsgBox "Salvage no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateSalvageNo2 = True
    Exit Function
ErrHandler:
    LogError "ValidateSalvageNo2", Err.Number, Err.Description
    ValidateSalvageNo2 = False
End Function

Public Function CheckInlandSalvage29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckInlandSalvage29 = "INVALID"
        Case cAmount > cLimit * 2
            CheckInlandSalvage29 = "REFER"
        Case cAmount > cLimit
            CheckInlandSalvage29 = "REVIEW"
        Case Else
            CheckInlandSalvage29 = "OK"
    End Select
End Function

Private Function ValidateInlandRef2() As Boolean
    On Error GoTo ErrHandler
    ValidateInlandRef2 = False
    If Len(Trim$(txtInlandRef.Text)) = 0 Then
        MsgBox "Inland ref is required.", vbExclamation, App.Title
        txtInlandRef.SetFocus
        Exit Function
    End If
    If Len(txtInlandRef.Text) > 12 Then
        MsgBox "Inland ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateInlandRef2 = True
    Exit Function
ErrHandler:
    LogError "ValidateInlandRef2", Err.Number, Err.Description
    ValidateInlandRef2 = False
End Function

