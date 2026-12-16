VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmAmerBrokerAllocationBrowse 
   Caption         =   "Amer Broker Allocation"
   ClientHeight    =   4080
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmAmerBrokerAllocationBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   4080
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblAllocationNo 
      Caption         =   "Allocation no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtAllocationNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   3600
   End
   Begin VB.Label lblBrokerRef 
      Caption         =   "Broker ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtBrokerRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   2400
   End
   Begin VB.Label lblNetAmount 
      Caption         =   "Net amount:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtNetAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   1800
   End
   Begin VB.Label lblTreatyRef 
      Caption         =   "Treaty ref:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtTreatyRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   2400
   End
   Begin VB.Label lblDeductibleAmount 
      Caption         =   "Deductible amount:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtDeductibleAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   3600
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
      Width           =   3600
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
Attribute VB_Name = "frmAmerBrokerAllocationBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_AllocationNo As String
Private m_BrokerRef As String
Private m_NetAmount As String
Private m_TreatyRef As String
Private m_DeductibleAmount As String
Private m_Priority As String
Private m_CargoClass As String
Private m_RatePct As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine flags amer broker allocation after the broker amends the slip
' Changed: 2009-02-03 HLP
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Amer Broker Allocation - " & modSession.CurrentUser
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
    If Not ValidateAllocationNo() Then Exit Function
    If Not ValidateBrokerRef() Then Exit Function
    If Not ValidateNetAmount() Then Exit Function
    If Not ValidateTreatyRef() Then Exit Function
    If Not ValidateDeductibleAmount() Then Exit Function
    If Not ValidatePriority() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE AMER_BROKER_ALLOCATION SET BROKER_REF = '" & Replace(txtBrokerRef.Text, "'", "''") & "' WHERE ALLOCATION_NO = '" & m_AllocationNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtAllocationNo_Change()
    m_Dirty = True
End Sub

Private Sub txtBrokerRef_Change()
    m_Dirty = True
End Sub

Private Sub txtNetAmount_Change()
    m_Dirty = True
End Sub

Private Sub txtTreatyRef_Change()
    m_Dirty = True
End Sub

Private Sub txtDeductibleAmount_Change()
    m_Dirty = True
End Sub

Private Sub txtPriority_Change()
    m_Dirty = True
End Sub

Private Function ValidateAllocationNo() As Boolean
    On Error GoTo ErrHandler
    ValidateAllocationNo = False
    If Len(Trim$(txtAllocationNo.Text)) = 0 Then
        MsgBox "Allocation no is required.", vbExclamation, App.Title
        txtAllocationNo.SetFocus
        Exit Function
    End If
    If Len(txtAllocationNo.Text) > 12 Then
        MsgBox "Allocation no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateAllocationNo = True
    Exit Function
ErrHandler:
    LogError "ValidateAllocationNo", Err.Number, Err.Description
    ValidateAllocationNo = False
End Function

Private Function ValidateBrokerRef() As Boolean
    On Error GoTo ErrHandler
    ValidateBrokerRef = False
    If Len(Trim$(txtBrokerRef.Text)) = 0 Then
        MsgBox "Broker ref is required.", vbExclamation, App.Title
        txtBrokerRef.SetFocus
        Exit Function
    End If
    If Len(txtBrokerRef.Text) > 16 Then
        MsgBox "Broker ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateBrokerRef = True
    Exit Function
ErrHandler:
    LogError "ValidateBrokerRef", Err.Number, Err.Description
    ValidateBrokerRef = False
End Function

Private Function ValidateNetAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateNetAmount = False
    If Not IsNumeric(txtNetAmount.Text) Then
        MsgBox "Net amount must be a number.", vbExclamation
        txtNetAmount.SetFocus
        Exit Function
    End If
    If CCur(txtNetAmount.Text) < 0 Or CCur(txtNetAmount.Text) > 1000000 Then
        MsgBox "Net amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateNetAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateNetAmount", Err.Number, Err.Description
    ValidateNetAmount = False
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

