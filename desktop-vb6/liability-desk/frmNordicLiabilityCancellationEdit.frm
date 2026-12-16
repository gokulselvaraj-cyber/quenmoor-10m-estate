VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmNordicLiabilityCancellationEdit 
   Caption         =   "Nordic Liability Cancellation"
   ClientHeight    =   5040
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmNordicLiabilityCancellationEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   5040
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblCancellationNo 
      Caption         =   "Cancellation no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtCancellationNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   2400
   End
   Begin VB.Label lblLiabilityRef 
      Caption         =   "Liability ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtLiabilityRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   3600
   End
   Begin VB.Label lblSettlementDate 
      Caption         =   "Settlement date:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox dtpSettlementDate 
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
   Begin VB.Label lblPortOfLoading 
      Caption         =   "Port of loading:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtPortOfLoading 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   2400
   End
   Begin VB.Label lblPerilCode 
      Caption         =   "Peril code:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.ComboBox cboPerilCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   1800
   End
   Begin VB.Label lblInsuredName 
      Caption         =   "Insured name:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtInsuredName 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   3600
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
Attribute VB_Name = "frmNordicLiabilityCancellationEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_CancellationNo As String
Private m_LiabilityRef As String
Private m_SettlementDate As String
Private m_CreatedTs As String
Private m_PortOfLoading As String
Private m_PerilCode As String
Private m_InsuredName As String
Private m_Quantity As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine archives nordic liability cancellation for the claims handler queue
' Changed: 2023-11-24 TVO
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Nordic Liability Cancellation - " & modSession.CurrentUser
    FillCodeList cboPerilCode, "PERIL_CODE"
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
    If Not ValidateCancellationNo() Then Exit Function
    If Not ValidateLiabilityRef() Then Exit Function
    If Not ValidateSettlementDate() Then Exit Function
    If Not ValidateCreatedTs() Then Exit Function
    If Not ValidatePortOfLoading() Then Exit Function
    If Not ValidatePerilCode() Then Exit Function
    If Not ValidateInsuredName() Then Exit Function
    If Not ValidateQuantity() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE NORDIC_LIABILITY_CANCELLATION SET LIABILITY_REF = '" & Replace(txtLiabilityRef.Text, "'", "''") & "' WHERE CANCELLATION_NO = '" & m_CancellationNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtCancellationNo_Change()
    m_Dirty = True
End Sub

Private Sub txtLiabilityRef_Change()
    m_Dirty = True
End Sub

Private Sub dtpSettlementDate_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedTs_Change()
    m_Dirty = True
End Sub

Private Sub txtPortOfLoading_Change()
    m_Dirty = True
End Sub

Private Sub cboPerilCode_Change()
    m_Dirty = True
End Sub

Private Sub txtInsuredName_Change()
    m_Dirty = True
End Sub

Private Sub txtQuantity_Change()
    m_Dirty = True
End Sub

Private Function ValidateCancellationNo() As Boolean
    On Error GoTo ErrHandler
    ValidateCancellationNo = False
    If Len(Trim$(txtCancellationNo.Text)) = 0 Then
        MsgBox "Cancellation no is required.", vbExclamation, App.Title
        txtCancellationNo.SetFocus
        Exit Function
    End If
    If Len(txtCancellationNo.Text) > 12 Then
        MsgBox "Cancellation no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateCancellationNo = True
    Exit Function
ErrHandler:
    LogError "ValidateCancellationNo", Err.Number, Err.Description
    ValidateCancellationNo = False
End Function

Private Function ValidateLiabilityRef() As Boolean
    On Error GoTo ErrHandler
    ValidateLiabilityRef = False
    If Len(Trim$(txtLiabilityRef.Text)) = 0 Then
        MsgBox "Liability ref is required.", vbExclamation, App.Title
        txtLiabilityRef.SetFocus
        Exit Function
    End If
    If Len(txtLiabilityRef.Text) > 10 Then
        MsgBox "Liability ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateLiabilityRef = True
    Exit Function
ErrHandler:
    LogError "ValidateLiabilityRef", Err.Number, Err.Description
    ValidateLiabilityRef = False
End Function

Private Function ValidateSettlementDate() As Boolean
    On Error GoTo ErrHandler
    ValidateSettlementDate = False
    If Not IsDate(dtpSettlementDate.Text) Then
        MsgBox "Enter a valid date for settlement date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpSettlementDate.Text) < DateSerial(2005, 1, 1) Then
        MsgBox "Settlement date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateSettlementDate = True
    Exit Function
ErrHandler:
    LogError "ValidateSettlementDate", Err.Number, Err.Description
    ValidateSettlementDate = False
End Function

Private Function ValidateCreatedTs() As Boolean
    On Error GoTo ErrHandler
    ValidateCreatedTs = False
    If Not IsDate(txtCreatedTs.Text) Then
        MsgBox "Enter a valid date for created ts.", vbExclamation
        Exit Function
    End If
    If CDate(txtCreatedTs.Text) < DateSerial(1995, 1, 1) Then
        MsgBox "Created ts is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateCreatedTs = True
    Exit Function
ErrHandler:
    LogError "ValidateCreatedTs", Err.Number, Err.Description
    ValidateCreatedTs = False
End Function

Private Function ValidatePortOfLoading() As Boolean
    On Error GoTo ErrHandler
    ValidatePortOfLoading = False
    If Len(Trim$(txtPortOfLoading.Text)) = 0 Then
        MsgBox "Port of loading is required.", vbExclamation, App.Title
        txtPortOfLoading.SetFocus
        Exit Function
    End If
    If Len(txtPortOfLoading.Text) > 5 Then
        MsgBox "Port of loading may not exceed 5 characters.", vbExclamation
        Exit Function
    End If
    ValidatePortOfLoading = True
    Exit Function
ErrHandler:
    LogError "ValidatePortOfLoading", Err.Number, Err.Description
    ValidatePortOfLoading = False
End Function

Private Function ValidatePerilCode() As Boolean
    On Error GoTo ErrHandler
    ValidatePerilCode = False
    If Len(Trim$(cboPerilCode.Text)) = 0 Then
        MsgBox "Peril code is required.", vbExclamation, App.Title
        cboPerilCode.SetFocus
        Exit Function
    End If
    If Len(cboPerilCode.Text) > 4 Then
        MsgBox "Peril code may not exceed 4 characters.", vbExclamation
        Exit Function
    End If
    ValidatePerilCode = True
    Exit Function
ErrHandler:
    LogError "ValidatePerilCode", Err.Number, Err.Description
    ValidatePerilCode = False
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

