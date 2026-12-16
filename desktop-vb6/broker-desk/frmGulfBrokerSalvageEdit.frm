VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmGulfBrokerSalvageEdit 
   Caption         =   "Gulf Broker Salvage"
   ClientHeight    =   4560
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   8100
   LinkTopic       =   "frmGulfBrokerSalvageEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   4560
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
      Width           =   2400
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
   Begin VB.Label lblPortOfLoading 
      Caption         =   "Port of loading:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtPortOfLoading 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   2400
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
      Width           =   2400
   End
   Begin VB.Label lblStatusCode 
      Caption         =   "Status code:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.ComboBox cboStatusCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   3600
   End
   Begin VB.Label lblContactEmail 
      Caption         =   "Contact email:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtContactEmail 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   2400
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
      Width           =   1800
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
Attribute VB_Name = "frmGulfBrokerSalvageEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_SalvageNo As String
Private m_BrokerRef As String
Private m_PortOfLoading As String
Private m_CreatedTs As String
Private m_StatusCode As String
Private m_ContactEmail As String
Private m_InsuredName As String
Private m_VesselName As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine screens gulf broker salvage for the claims handler queue
' Changed: 2012-08-11 CRH
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Gulf Broker Salvage - " & modSession.CurrentUser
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
    If Not ValidateBrokerRef() Then Exit Function
    If Not ValidatePortOfLoading() Then Exit Function
    If Not ValidateCreatedTs() Then Exit Function
    If Not ValidateStatusCode() Then Exit Function
    If Not ValidateContactEmail() Then Exit Function
    If Not ValidateInsuredName() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE GULF_BROKER_SALVAGE SET BROKER_REF = '" & Replace(txtBrokerRef.Text, "'", "''") & "' WHERE SALVAGE_NO = '" & m_SalvageNo & "'"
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

Private Sub txtBrokerRef_Change()
    m_Dirty = True
End Sub

Private Sub txtPortOfLoading_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedTs_Change()
    m_Dirty = True
End Sub

Private Sub cboStatusCode_Change()
    m_Dirty = True
End Sub

Private Sub txtContactEmail_Change()
    m_Dirty = True
End Sub

Private Sub txtInsuredName_Change()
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

Private Function ValidateCreatedTs() As Boolean
    On Error GoTo ErrHandler
    ValidateCreatedTs = False
    If Not IsDate(txtCreatedTs.Text) Then
        MsgBox "Enter a valid date for created ts.", vbExclamation
        Exit Function
    End If
    If CDate(txtCreatedTs.Text) < DateSerial(2003, 1, 1) Then
        MsgBox "Created ts is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateCreatedTs = True
    Exit Function
ErrHandler:
    LogError "ValidateCreatedTs", Err.Number, Err.Description
    ValidateCreatedTs = False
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

