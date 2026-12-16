VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmIberiaOffshoreEndorsementBrowse 
   Caption         =   "Iberia Offshore Endorsement"
   ClientHeight    =   5040
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   8100
   LinkTopic       =   "frmIberiaOffshoreEndorsementBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   5040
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
      Width           =   3600
   End
   Begin VB.Label lblOffshoreRef 
      Caption         =   "Offshore ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtOffshoreRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   1800
   End
   Begin VB.Label lblTreatyRef 
      Caption         =   "Treaty ref:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtTreatyRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   1800
   End
   Begin VB.Label lblSettlementDate 
      Caption         =   "Settlement date:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox dtpSettlementDate 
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
   Begin VB.Label lblInsuredName 
      Caption         =   "Insured name:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtInsuredName 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   3600
   End
   Begin VB.Label lblVesselName 
      Caption         =   "Vessel name:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtVesselName 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   2400
   End
   Begin VB.Label lblBrokerRef 
      Caption         =   "Broker ref:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.TextBox txtBrokerRef 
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
Attribute VB_Name = "frmIberiaOffshoreEndorsementBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_EndorsementNo As String
Private m_OffshoreRef As String
Private m_TreatyRef As String
Private m_SettlementDate As String
Private m_CreatedBy As String
Private m_InsuredName As String
Private m_VesselName As String
Private m_BrokerRef As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine screens iberia offshore endorsement ahead of the audit cut-off
' Changed: 2011-10-13 DNA
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Iberia Offshore Endorsement - " & modSession.CurrentUser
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
    If Not ValidateOffshoreRef() Then Exit Function
    If Not ValidateTreatyRef() Then Exit Function
    If Not ValidateSettlementDate() Then Exit Function
    If Not ValidateCreatedBy() Then Exit Function
    If Not ValidateInsuredName() Then Exit Function
    If Not ValidateVesselName() Then Exit Function
    If Not ValidateBrokerRef() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE IBERIA_OFFSHORE_ENDORSEMENT SET OFFSHORE_REF = '" & Replace(txtOffshoreRef.Text, "'", "''") & "' WHERE ENDORSEMENT_NO = '" & m_EndorsementNo & "'"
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

Private Sub txtOffshoreRef_Change()
    m_Dirty = True
End Sub

Private Sub txtTreatyRef_Change()
    m_Dirty = True
End Sub

Private Sub dtpSettlementDate_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedBy_Change()
    m_Dirty = True
End Sub

Private Sub txtInsuredName_Change()
    m_Dirty = True
End Sub

Private Sub txtVesselName_Change()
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

Private Function ValidateOffshoreRef() As Boolean
    On Error GoTo ErrHandler
    ValidateOffshoreRef = False
    If Len(Trim$(txtOffshoreRef.Text)) = 0 Then
        MsgBox "Offshore ref is required.", vbExclamation, App.Title
        txtOffshoreRef.SetFocus
        Exit Function
    End If
    If Len(txtOffshoreRef.Text) > 16 Then
        MsgBox "Offshore ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateOffshoreRef = True
    Exit Function
ErrHandler:
    LogError "ValidateOffshoreRef", Err.Number, Err.Description
    ValidateOffshoreRef = False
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

Private Function ValidateSettlementDate() As Boolean
    On Error GoTo ErrHandler
    ValidateSettlementDate = False
    If Not IsDate(dtpSettlementDate.Text) Then
        MsgBox "Enter a valid date for settlement date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpSettlementDate.Text) < DateSerial(1985, 1, 1) Then
        MsgBox "Settlement date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateSettlementDate = True
    Exit Function
ErrHandler:
    LogError "ValidateSettlementDate", Err.Number, Err.Description
    ValidateSettlementDate = False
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

