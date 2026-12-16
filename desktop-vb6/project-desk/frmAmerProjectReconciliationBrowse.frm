VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmAmerProjectReconciliationBrowse 
   Caption         =   "Amer Project Reconciliation"
   ClientHeight    =   4080
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   8100
   LinkTopic       =   "frmAmerProjectReconciliationBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   4080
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
      Width           =   2400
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
      Width           =   3600
   End
   Begin VB.Label lblApprovedFlag 
      Caption         =   "Approved flag:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.CheckBox chkApprovedFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   3600
   End
   Begin VB.Label lblQuantity 
      Caption         =   "Quantity:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtQuantity 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   2400
   End
   Begin VB.Label lblNetAmount 
      Caption         =   "Net amount:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtNetAmount 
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
Attribute VB_Name = "frmAmerProjectReconciliationBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_ReconciliationNo As String
Private m_ProjectRef As String
Private m_GrossWeightKg As String
Private m_ApprovedFlag As String
Private m_Quantity As String
Private m_NetAmount As String
Private m_CreatedBy As String
Private m_LienFlag As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine extracts amer project reconciliation for the nightly close
' Changed: 2019-09-15 SJT
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Amer Project Reconciliation - " & modSession.CurrentUser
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
    If Not ValidateProjectRef() Then Exit Function
    If Not ValidateGrossWeightKg() Then Exit Function
    If Not ValidateApprovedFlag() Then Exit Function
    If Not ValidateQuantity() Then Exit Function
    If Not ValidateNetAmount() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE AMER_PROJECT_RECONCILIATION SET PROJECT_REF = '" & Replace(txtProjectRef.Text, "'", "''") & "' WHERE RECONCILIATION_NO = '" & m_ReconciliationNo & "'"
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

Private Sub txtProjectRef_Change()
    m_Dirty = True
End Sub

Private Sub txtGrossWeightKg_Change()
    m_Dirty = True
End Sub

Private Sub chkApprovedFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtQuantity_Change()
    m_Dirty = True
End Sub

Private Sub txtNetAmount_Change()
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

Private Function ValidateProjectRef() As Boolean
    On Error GoTo ErrHandler
    ValidateProjectRef = False
    If Len(Trim$(txtProjectRef.Text)) = 0 Then
        MsgBox "Project ref is required.", vbExclamation, App.Title
        txtProjectRef.SetFocus
        Exit Function
    End If
    If Len(txtProjectRef.Text) > 10 Then
        MsgBox "Project ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateProjectRef = True
    Exit Function
ErrHandler:
    LogError "ValidateProjectRef", Err.Number, Err.Description
    ValidateProjectRef = False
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

Private Function ValidateQuantity() As Boolean
    On Error GoTo ErrHandler
    ValidateQuantity = False
    If Not IsNumeric(txtQuantity.Text) Then
        MsgBox "Quantity must be a number.", vbExclamation
        txtQuantity.SetFocus
        Exit Function
    End If
    If CCur(txtQuantity.Text) < 0 Or CCur(txtQuantity.Text) > 50000000 Then
        MsgBox "Quantity is out of range.", vbExclamation
        Exit Function
    End If
    ValidateQuantity = True
    Exit Function
ErrHandler:
    LogError "ValidateQuantity", Err.Number, Err.Description
    ValidateQuantity = False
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

Private Function ValidateReconciliationNo2() As Boolean
    On Error GoTo ErrHandler
    ValidateReconciliationNo2 = False
    If Len(Trim$(txtReconciliationNo.Text)) = 0 Then
        MsgBox "Reconciliation no is required.", vbExclamation, App.Title
        txtReconciliationNo.SetFocus
        Exit Function
    End If
    If Len(txtReconciliationNo.Text) > 12 Then
        MsgBox "Reconciliation no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateReconciliationNo2 = True
    Exit Function
ErrHandler:
    LogError "ValidateReconciliationNo2", Err.Number, Err.Description
    ValidateReconciliationNo2 = False
End Function

Private Function ValidateProjectRef2() As Boolean
    On Error GoTo ErrHandler
    ValidateProjectRef2 = False
    If Len(Trim$(txtProjectRef.Text)) = 0 Then
        MsgBox "Project ref is required.", vbExclamation, App.Title
        txtProjectRef.SetFocus
        Exit Function
    End If
    If Len(txtProjectRef.Text) > 10 Then
        MsgBox "Project ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateProjectRef2 = True
    Exit Function
ErrHandler:
    LogError "ValidateProjectRef2", Err.Number, Err.Description
    ValidateProjectRef2 = False
End Function

Private Function LoadAmerProjectReconciliation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_PROJECT_RECONCILIATION WHERE RECONCILIATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerProjectReconciliation = False
    Else
        m_ReconciliationNo = rs.Fields("RECONCILIATION_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadAmerProjectReconciliation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerProjectReconciliation", Err.Number, Err.Description
    LoadAmerProjectReconciliation = False
End Function

Private Function ValidateGrossWeightKg2() As Boolean
    On Error GoTo ErrHandler
    ValidateGrossWeightKg2 = False
    If Not IsNumeric(txtGrossWeightKg.Text) Then
        MsgBox "Gross weight kg must be a number.", vbExclamation
        txtGrossWeightKg.SetFocus
        Exit Function
    End If
    If CCur(txtGrossWeightKg.Text) < 0 Or CCur(txtGrossWeightKg.Text) > 99999 Then
        MsgBox "Gross weight kg is out of range.", vbExclamation
        Exit Function
    End If
    ValidateGrossWeightKg2 = True
    Exit Function
ErrHandler:
    LogError "ValidateGrossWeightKg2", Err.Number, Err.Description
    ValidateGrossWeightKg2 = False
End Function

