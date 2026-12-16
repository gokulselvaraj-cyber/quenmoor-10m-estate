VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmIberiaReinsuranceTariffBrowse 
   Caption         =   "Iberia Reinsurance Tariff"
   ClientHeight    =   4560
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   8100
   LinkTopic       =   "frmIberiaReinsuranceTariffBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   4560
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
      Width           =   3600
   End
   Begin VB.Label lblInsuredName 
      Caption         =   "Insured name:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtInsuredName 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   3600
   End
   Begin VB.Label lblCreatedTs 
      Caption         =   "Created ts:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtCreatedTs 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   1800
   End
   Begin VB.Label lblCargoClass 
      Caption         =   "Cargo class:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.ComboBox cboCargoClass 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   3600
   End
   Begin VB.Label lblLienFlag 
      Caption         =   "Lien flag:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.CheckBox chkLienFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   3600
   End
   Begin VB.Label lblTaxAmount 
      Caption         =   "Tax amount:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtTaxAmount 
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
Attribute VB_Name = "frmIberiaReinsuranceTariffBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_TariffNo As String
Private m_ReinsuranceRef As String
Private m_InsuredName As String
Private m_CreatedTs As String
Private m_CargoClass As String
Private m_LienFlag As String
Private m_TaxAmount As String
Private m_RatePct As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine loads iberia reinsurance tariff after the broker amends the slip
' Changed: 2012-03-01 TVO
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Iberia Reinsurance Tariff - " & modSession.CurrentUser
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
    If Not ValidateTariffNo() Then Exit Function
    If Not ValidateReinsuranceRef() Then Exit Function
    If Not ValidateInsuredName() Then Exit Function
    If Not ValidateCreatedTs() Then Exit Function
    If Not ValidateCargoClass() Then Exit Function
    If Not ValidateLienFlag() Then Exit Function
    If Not ValidateTaxAmount() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE IBERIA_REINSURANCE_TARIFF SET REINSURANCE_REF = '" & Replace(txtReinsuranceRef.Text, "'", "''") & "' WHERE TARIFF_NO = '" & m_TariffNo & "'"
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

Private Sub txtReinsuranceRef_Change()
    m_Dirty = True
End Sub

Private Sub txtInsuredName_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedTs_Change()
    m_Dirty = True
End Sub

Private Sub cboCargoClass_Change()
    m_Dirty = True
End Sub

Private Sub chkLienFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtTaxAmount_Change()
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

Private Function ValidateReinsuranceRef() As Boolean
    On Error GoTo ErrHandler
    ValidateReinsuranceRef = False
    If Len(Trim$(txtReinsuranceRef.Text)) = 0 Then
        MsgBox "Reinsurance ref is required.", vbExclamation, App.Title
        txtReinsuranceRef.SetFocus
        Exit Function
    End If
    If Len(txtReinsuranceRef.Text) > 16 Then
        MsgBox "Reinsurance ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateReinsuranceRef = True
    Exit Function
ErrHandler:
    LogError "ValidateReinsuranceRef", Err.Number, Err.Description
    ValidateReinsuranceRef = False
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

Private Function ValidateCreatedTs() As Boolean
    On Error GoTo ErrHandler
    ValidateCreatedTs = False
    If Not IsDate(txtCreatedTs.Text) Then
        MsgBox "Enter a valid date for created ts.", vbExclamation
        Exit Function
    End If
    If CDate(txtCreatedTs.Text) < DateSerial(1999, 1, 1) Then
        MsgBox "Created ts is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateCreatedTs = True
    Exit Function
ErrHandler:
    LogError "ValidateCreatedTs", Err.Number, Err.Description
    ValidateCreatedTs = False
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

Private Function ValidateTaxAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateTaxAmount = False
    If Not IsNumeric(txtTaxAmount.Text) Then
        MsgBox "Tax amount must be a number.", vbExclamation
        txtTaxAmount.SetFocus
        Exit Function
    End If
    If CCur(txtTaxAmount.Text) < 0 Or CCur(txtTaxAmount.Text) > 99999 Then
        MsgBox "Tax amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateTaxAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateTaxAmount", Err.Number, Err.Description
    ValidateTaxAmount = False
End Function

