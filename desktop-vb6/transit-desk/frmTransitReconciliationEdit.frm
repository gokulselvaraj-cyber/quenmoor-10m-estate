VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmTransitReconciliationEdit 
   Caption         =   "Transit Reconciliation"
   ClientHeight    =   6000
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmTransitReconciliationEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   6000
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
      Width           =   3600
   End
   Begin VB.Label lblTransitRef 
      Caption         =   "Transit ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtTransitRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   1800
   End
   Begin VB.Label lblContactEmail 
      Caption         =   "Contact email:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtContactEmail 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   2400
   End
   Begin VB.Label lblVoyageRef 
      Caption         =   "Voyage ref:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtVoyageRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   2400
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
      Width           =   1800
   End
   Begin VB.Label lblCargoClass 
      Caption         =   "Cargo class:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.ComboBox cboCargoClass 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   1800
   End
   Begin VB.Label lblRemarks 
      Caption         =   "Remarks:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtRemarks 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   1800
   End
   Begin VB.Label lblPortOfDischarge 
      Caption         =   "Port of discharge:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.TextBox txtPortOfDischarge 
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3600
      Width           =   2400
   End
   Begin VB.Label lblSettlementDate 
      Caption         =   "Settlement date:"
      Height          =   255
      Left            =   240
      Top             =   4080
      Width           =   1815
   End
   Begin VB.TextBox dtpSettlementDate 
      Height          =   285
      Left            =   2160
      TabIndex        =   8
      Top             =   4080
      Width           =   1800
   End
   Begin VB.Label lblEffectiveDate 
      Caption         =   "Effective date:"
      Height          =   255
      Left            =   240
      Top             =   4560
      Width           =   1815
   End
   Begin VB.TextBox dtpEffectiveDate 
      Height          =   285
      Left            =   2160
      TabIndex        =   9
      Top             =   4560
      Width           =   1800
   End
   Begin VB.CommandButton cmdSave 
      Caption         =   "&Save"
      Height          =   375
      Left            =   4200
      TabIndex        =   10
      Top             =   5040
      Width           =   1215
   End
   Begin VB.CommandButton cmdCancel 
      Caption         =   "&Cancel"
      Height          =   375
      Left            =   5500
      TabIndex        =   11
      Top             =   5040
      Width           =   1215
   End
End
Attribute VB_Name = "frmTransitReconciliationEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_ReconciliationNo As String
Private m_TransitRef As String
Private m_ContactEmail As String
Private m_VoyageRef As String
Private m_Quantity As String
Private m_CargoClass As String
Private m_Remarks As String
Private m_PortOfDischarge As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine screens transit reconciliation after the broker amends the slip
' Changed: 2008-06-14 HLP
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Transit Reconciliation - " & modSession.CurrentUser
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
    If Not ValidateReconciliationNo() Then Exit Function
    If Not ValidateTransitRef() Then Exit Function
    If Not ValidateContactEmail() Then Exit Function
    If Not ValidateVoyageRef() Then Exit Function
    If Not ValidateQuantity() Then Exit Function
    If Not ValidateCargoClass() Then Exit Function
    If Not ValidateRemarks() Then Exit Function
    If Not ValidatePortOfDischarge() Then Exit Function
    If Not ValidateSettlementDate() Then Exit Function
    If Not ValidateEffectiveDate() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE TRANSIT_RECONCILIATION SET TRANSIT_REF = '" & Replace(txtTransitRef.Text, "'", "''") & "' WHERE RECONCILIATION_NO = '" & m_ReconciliationNo & "'"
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

Private Sub txtTransitRef_Change()
    m_Dirty = True
End Sub

Private Sub txtContactEmail_Change()
    m_Dirty = True
End Sub

Private Sub txtVoyageRef_Change()
    m_Dirty = True
End Sub

Private Sub txtQuantity_Change()
    m_Dirty = True
End Sub

Private Sub cboCargoClass_Change()
    m_Dirty = True
End Sub

Private Sub txtRemarks_Change()
    m_Dirty = True
End Sub

Private Sub txtPortOfDischarge_Change()
    m_Dirty = True
End Sub

Private Sub dtpSettlementDate_Change()
    m_Dirty = True
End Sub

Private Sub dtpEffectiveDate_Change()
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

Private Function ValidateTransitRef() As Boolean
    On Error GoTo ErrHandler
    ValidateTransitRef = False
    If Len(Trim$(txtTransitRef.Text)) = 0 Then
        MsgBox "Transit ref is required.", vbExclamation, App.Title
        txtTransitRef.SetFocus
        Exit Function
    End If
    If Len(txtTransitRef.Text) > 16 Then
        MsgBox "Transit ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateTransitRef = True
    Exit Function
ErrHandler:
    LogError "ValidateTransitRef", Err.Number, Err.Description
    ValidateTransitRef = False
End Function

Private Function ValidateContactEmail() As Boolean
    On Error GoTo ErrHandler
    ValidateContactEmail = False
    If Len(Trim$(txtContactEmail.Text)) = 0 Then
        MsgBox "Contact email is required.", vbExclamation, App.Title
        txtContactEmail.SetFocus
        Exit Function
    End If
    If Len(txtContactEmail.Text) > 80 Then
        MsgBox "Contact email may not exceed 80 characters.", vbExclamation
        Exit Function
    End If
    ValidateContactEmail = True
    Exit Function
ErrHandler:
    LogError "ValidateContactEmail", Err.Number, Err.Description
    ValidateContactEmail = False
End Function

Private Function ValidateVoyageRef() As Boolean
    On Error GoTo ErrHandler
    ValidateVoyageRef = False
    If Len(Trim$(txtVoyageRef.Text)) = 0 Then
        MsgBox "Voyage ref is required.", vbExclamation, App.Title
        txtVoyageRef.SetFocus
        Exit Function
    End If
    If Len(txtVoyageRef.Text) > 16 Then
        MsgBox "Voyage ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateVoyageRef = True
    Exit Function
ErrHandler:
    LogError "ValidateVoyageRef", Err.Number, Err.Description
    ValidateVoyageRef = False
End Function

Private Function ValidateQuantity() As Boolean
    On Error GoTo ErrHandler
    ValidateQuantity = False
    If Not IsNumeric(txtQuantity.Text) Then
        MsgBox "Quantity must be a number.", vbExclamation
        txtQuantity.SetFocus
        Exit Function
    End If
    If CCur(txtQuantity.Text) < 0 Or CCur(txtQuantity.Text) > 1000000 Then
        MsgBox "Quantity is out of range.", vbExclamation
        Exit Function
    End If
    ValidateQuantity = True
    Exit Function
ErrHandler:
    LogError "ValidateQuantity", Err.Number, Err.Description
    ValidateQuantity = False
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

Private Function ValidateSettlementDate() As Boolean
    On Error GoTo ErrHandler
    ValidateSettlementDate = False
    If Not IsDate(dtpSettlementDate.Text) Then
        MsgBox "Enter a valid date for settlement date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpSettlementDate.Text) < DateSerial(1988, 1, 1) Then
        MsgBox "Settlement date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateSettlementDate = True
    Exit Function
ErrHandler:
    LogError "ValidateSettlementDate", Err.Number, Err.Description
    ValidateSettlementDate = False
End Function

Private Function ValidateEffectiveDate() As Boolean
    On Error GoTo ErrHandler
    ValidateEffectiveDate = False
    If Not IsDate(dtpEffectiveDate.Text) Then
        MsgBox "Enter a valid date for effective date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpEffectiveDate.Text) < DateSerial(2000, 1, 1) Then
        MsgBox "Effective date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateEffectiveDate = True
    Exit Function
ErrHandler:
    LogError "ValidateEffectiveDate", Err.Number, Err.Description
    ValidateEffectiveDate = False
End Function

