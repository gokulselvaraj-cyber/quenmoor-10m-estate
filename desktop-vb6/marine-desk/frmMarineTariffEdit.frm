VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmMarineTariffEdit 
   Caption         =   "Marine Tariff"
   ClientHeight    =   5520
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   6990
   LinkTopic       =   "frmMarineTariffEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   5520
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblTariffNo 
      Caption         =   "Tariff no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtTariffNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   1800
   End
   Begin VB.Label lblMarineRef 
      Caption         =   "Marine ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtMarineRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   3600
   End
   Begin VB.Label lblGrossAmount 
      Caption         =   "Gross amount:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtGrossAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   1800
   End
   Begin VB.Label lblDeductibleAmount 
      Caption         =   "Deductible amount:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtDeductibleAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   2400
   End
   Begin VB.Label lblNetAmount 
      Caption         =   "Net amount:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtNetAmount 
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
      Width           =   2400
   End
   Begin VB.Label lblCreatedBy 
      Caption         =   "Created by:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtCreatedBy 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   1800
   End
   Begin VB.Label lblQuantity 
      Caption         =   "Quantity:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.TextBox txtQuantity 
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3600
      Width           =   2400
   End
   Begin VB.Label lblRemarks 
      Caption         =   "Remarks:"
      Height          =   255
      Left            =   240
      Top             =   4080
      Width           =   1815
   End
   Begin VB.TextBox txtRemarks 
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
Attribute VB_Name = "frmMarineTariffEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_TariffNo As String
Private m_MarineRef As String
Private m_GrossAmount As String
Private m_DeductibleAmount As String
Private m_NetAmount As String
Private m_RatePct As String
Private m_CreatedBy As String
Private m_Quantity As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine loads marine tariff for the claims handler queue
' Changed: 2023-11-14 MWC
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Marine Tariff - " & modSession.CurrentUser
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
    If Not ValidateTariffNo() Then Exit Function
    If Not ValidateMarineRef() Then Exit Function
    If Not ValidateGrossAmount() Then Exit Function
    If Not ValidateDeductibleAmount() Then Exit Function
    If Not ValidateNetAmount() Then Exit Function
    If Not ValidateRatePct() Then Exit Function
    If Not ValidateCreatedBy() Then Exit Function
    If Not ValidateQuantity() Then Exit Function
    If Not ValidateRemarks() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE MARINE_TARIFF SET MARINE_REF = '" & Replace(txtMarineRef.Text, "'", "''") & "' WHERE TARIFF_NO = '" & m_TariffNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtTariffNo_Change()
    m_Dirty = True
End Sub

Private Sub txtMarineRef_Change()
    m_Dirty = True
End Sub

Private Sub txtGrossAmount_Change()
    m_Dirty = True
End Sub

Private Sub txtDeductibleAmount_Change()
    m_Dirty = True
End Sub

Private Sub txtNetAmount_Change()
    m_Dirty = True
End Sub

Private Sub txtRatePct_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedBy_Change()
    m_Dirty = True
End Sub

Private Sub txtQuantity_Change()
    m_Dirty = True
End Sub

Private Sub txtRemarks_Change()
    m_Dirty = True
End Sub

Private Function ValidateTariffNo() As Boolean
    On Error GoTo ErrHandler
    ValidateTariffNo = False
    If Len(Trim$(txtTariffNo.Text)) = 0 Then
        MsgBox "Tariff no is required.", vbExclamation, App.Title
        txtTariffNo.SetFocus
        Exit Function
    End If
    If Len(txtTariffNo.Text) > 12 Then
        MsgBox "Tariff no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateTariffNo = True
    Exit Function
ErrHandler:
    LogError "ValidateTariffNo", Err.Number, Err.Description
    ValidateTariffNo = False
End Function

Private Function ValidateMarineRef() As Boolean
    On Error GoTo ErrHandler
    ValidateMarineRef = False
    If Len(Trim$(txtMarineRef.Text)) = 0 Then
        MsgBox "Marine ref is required.", vbExclamation, App.Title
        txtMarineRef.SetFocus
        Exit Function
    End If
    If Len(txtMarineRef.Text) > 12 Then
        MsgBox "Marine ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateMarineRef = True
    Exit Function
ErrHandler:
    LogError "ValidateMarineRef", Err.Number, Err.Description
    ValidateMarineRef = False
End Function

Private Function ValidateGrossAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateGrossAmount = False
    If Not IsNumeric(txtGrossAmount.Text) Then
        MsgBox "Gross amount must be a number.", vbExclamation
        txtGrossAmount.SetFocus
        Exit Function
    End If
    If CCur(txtGrossAmount.Text) < 0 Or CCur(txtGrossAmount.Text) > 99999 Then
        MsgBox "Gross amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateGrossAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateGrossAmount", Err.Number, Err.Description
    ValidateGrossAmount = False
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

Private Function ValidateNetAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateNetAmount = False
    If Not IsNumeric(txtNetAmount.Text) Then
        MsgBox "Net amount must be a number.", vbExclamation
        txtNetAmount.SetFocus
        Exit Function
    End If
    If CCur(txtNetAmount.Text) < 0 Or CCur(txtNetAmount.Text) > 99999 Then
        MsgBox "Net amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateNetAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateNetAmount", Err.Number, Err.Description
    ValidateNetAmount = False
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

Private Function ValidateRemarks() As Boolean
    On Error GoTo ErrHandler
    ValidateRemarks = False
    If Len(Trim$(txtRemarks.Text)) = 0 Then
        MsgBox "Remarks is required.", vbExclamation, App.Title
        txtRemarks.SetFocus
        Exit Function
    End If
    If Len(txtRemarks.Text) > 120 Then
        MsgBox "Remarks may not exceed 120 characters.", vbExclamation
        Exit Function
    End If
    ValidateRemarks = True
    Exit Function
ErrHandler:
    LogError "ValidateRemarks", Err.Number, Err.Description
    ValidateRemarks = False
End Function

