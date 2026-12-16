VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmStorageEndorsementEdit 
   Caption         =   "Storage Endorsement"
   ClientHeight    =   5520
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   8100
   LinkTopic       =   "frmStorageEndorsementEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   5520
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblEndorsementNo 
      Caption         =   "Endorsement no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtEndorsementNo 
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
   Begin VB.Label lblLienFlag 
      Caption         =   "Lien flag:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.CheckBox chkLienFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   2400
   End
   Begin VB.Label lblCurrencyCode 
      Caption         =   "Currency code:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.ComboBox cboCurrencyCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   2400
   End
   Begin VB.Label lblReserveAmount 
      Caption         =   "Reserve amount:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtReserveAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   1800
   End
   Begin VB.Label lblVesselName 
      Caption         =   "Vessel name:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtVesselName 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   1800
   End
   Begin VB.Label lblPortOfLoading 
      Caption         =   "Port of loading:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtPortOfLoading 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   3600
   End
   Begin VB.Label lblCreatedTs 
      Caption         =   "Created ts:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.TextBox txtCreatedTs 
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3600
      Width           =   1800
   End
   Begin VB.Label lblBrokerRef 
      Caption         =   "Broker ref:"
      Height          =   255
      Left            =   240
      Top             =   4080
      Width           =   1815
   End
   Begin VB.TextBox txtBrokerRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   8
      Top             =   4080
      Width           =   1800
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
Attribute VB_Name = "frmStorageEndorsementEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_EndorsementNo As String
Private m_StorageRef As String
Private m_LienFlag As String
Private m_CurrencyCode As String
Private m_ReserveAmount As String
Private m_VesselName As String
Private m_PortOfLoading As String
Private m_CreatedTs As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine approves storage endorsement for the nightly close
' Changed: 2011-02-06 MWC
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Storage Endorsement - " & modSession.CurrentUser
    FillCodeList cboCurrencyCode, "CURRENCY_CODE"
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
    If Not ValidateEndorsementNo() Then Exit Function
    If Not ValidateStorageRef() Then Exit Function
    If Not ValidateLienFlag() Then Exit Function
    If Not ValidateCurrencyCode() Then Exit Function
    If Not ValidateReserveAmount() Then Exit Function
    If Not ValidateVesselName() Then Exit Function
    If Not ValidatePortOfLoading() Then Exit Function
    If Not ValidateCreatedTs() Then Exit Function
    If Not ValidateBrokerRef() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE STORAGE_ENDORSEMENT SET STORAGE_REF = '" & Replace(txtStorageRef.Text, "'", "''") & "' WHERE ENDORSEMENT_NO = '" & m_EndorsementNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtEndorsementNo_Change()
    m_Dirty = True
End Sub

Private Sub txtStorageRef_Change()
    m_Dirty = True
End Sub

Private Sub chkLienFlag_Change()
    m_Dirty = True
End Sub

Private Sub cboCurrencyCode_Change()
    m_Dirty = True
End Sub

Private Sub txtReserveAmount_Change()
    m_Dirty = True
End Sub

Private Sub txtVesselName_Change()
    m_Dirty = True
End Sub

Private Sub txtPortOfLoading_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedTs_Change()
    m_Dirty = True
End Sub

Private Sub txtBrokerRef_Change()
    m_Dirty = True
End Sub

Private Function ValidateEndorsementNo() As Boolean
    On Error GoTo ErrHandler
    ValidateEndorsementNo = False
    If Len(Trim$(txtEndorsementNo.Text)) = 0 Then
        MsgBox "Endorsement no is required.", vbExclamation, App.Title
        txtEndorsementNo.SetFocus
        Exit Function
    End If
    If Len(txtEndorsementNo.Text) > 12 Then
        MsgBox "Endorsement no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateEndorsementNo = True
    Exit Function
ErrHandler:
    LogError "ValidateEndorsementNo", Err.Number, Err.Description
    ValidateEndorsementNo = False
End Function

Private Function ValidateStorageRef() As Boolean
    On Error GoTo ErrHandler
    ValidateStorageRef = False
    If Len(Trim$(txtStorageRef.Text)) = 0 Then
        MsgBox "Storage ref is required.", vbExclamation, App.Title
        txtStorageRef.SetFocus
        Exit Function
    End If
    If Len(txtStorageRef.Text) > 12 Then
        MsgBox "Storage ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateStorageRef = True
    Exit Function
ErrHandler:
    LogError "ValidateStorageRef", Err.Number, Err.Description
    ValidateStorageRef = False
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

Private Function ValidateCurrencyCode() As Boolean
    On Error GoTo ErrHandler
    ValidateCurrencyCode = False
    If Len(Trim$(cboCurrencyCode.Text)) = 0 Then
        MsgBox "Currency code is required.", vbExclamation, App.Title
        cboCurrencyCode.SetFocus
        Exit Function
    End If
    If Len(cboCurrencyCode.Text) > 3 Then
        MsgBox "Currency code may not exceed 3 characters.", vbExclamation
        Exit Function
    End If
    ValidateCurrencyCode = True
    Exit Function
ErrHandler:
    LogError "ValidateCurrencyCode", Err.Number, Err.Description
    ValidateCurrencyCode = False
End Function

Private Function ValidateReserveAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateReserveAmount = False
    If Not IsNumeric(txtReserveAmount.Text) Then
        MsgBox "Reserve amount must be a number.", vbExclamation
        txtReserveAmount.SetFocus
        Exit Function
    End If
    If CCur(txtReserveAmount.Text) < 0 Or CCur(txtReserveAmount.Text) > 99999 Then
        MsgBox "Reserve amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateReserveAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateReserveAmount", Err.Number, Err.Description
    ValidateReserveAmount = False
End Function

Private Function ValidateVesselName() As Boolean
    On Error GoTo ErrHandler
    ValidateVesselName = False
    If Len(Trim$(txtVesselName.Text)) = 0 Then
        MsgBox "Vessel name is required.", vbExclamation, App.Title
        txtVesselName.SetFocus
        Exit Function
    End If
    If Len(txtVesselName.Text) > 40 Then
        MsgBox "Vessel name may not exceed 40 characters.", vbExclamation
        Exit Function
    End If
    ValidateVesselName = True
    Exit Function
ErrHandler:
    LogError "ValidateVesselName", Err.Number, Err.Description
    ValidateVesselName = False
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
    If CDate(txtCreatedTs.Text) < DateSerial(1991, 1, 1) Then
        MsgBox "Created ts is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateCreatedTs = True
    Exit Function
ErrHandler:
    LogError "ValidateCreatedTs", Err.Number, Err.Description
    ValidateCreatedTs = False
End Function

Private Function ValidateBrokerRef() As Boolean
    On Error GoTo ErrHandler
    ValidateBrokerRef = False
    If Len(Trim$(txtBrokerRef.Text)) = 0 Then
        MsgBox "Broker ref is required.", vbExclamation, App.Title
        txtBrokerRef.SetFocus
        Exit Function
    End If
    If Len(txtBrokerRef.Text) > 14 Then
        MsgBox "Broker ref may not exceed 14 characters.", vbExclamation
        Exit Function
    End If
    ValidateBrokerRef = True
    Exit Function
ErrHandler:
    LogError "ValidateBrokerRef", Err.Number, Err.Description
    ValidateBrokerRef = False
End Function

