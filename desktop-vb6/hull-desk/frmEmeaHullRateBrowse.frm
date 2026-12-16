VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmEmeaHullRateBrowse 
   Caption         =   "Emea Hull Rate"
   ClientHeight    =   4560
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   6990
   LinkTopic       =   "frmEmeaHullRateBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   4560
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblRateNo 
      Caption         =   "Rate no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtRateNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   1800
   End
   Begin VB.Label lblHullRef 
      Caption         =   "Hull ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtHullRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   2400
   End
   Begin VB.Label lblPortOfDischarge 
      Caption         =   "Port of discharge:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtPortOfDischarge 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   3600
   End
   Begin VB.Label lblExpiryDate 
      Caption         =   "Expiry date:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox dtpExpiryDate 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   3600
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
      Width           =   3600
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
Attribute VB_Name = "frmEmeaHullRateBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_RateNo As String
Private m_HullRef As String
Private m_PortOfDischarge As String
Private m_ExpiryDate As String
Private m_CargoClass As String
Private m_ContactEmail As String
Private m_VesselName As String
Private m_BrokerRef As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine recalculates emea hull rate when the surveyor report arrives
' Changed: 2001-03-08 AJS
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Emea Hull Rate - " & modSession.CurrentUser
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
    If Not ValidateRateNo() Then Exit Function
    If Not ValidateHullRef() Then Exit Function
    If Not ValidatePortOfDischarge() Then Exit Function
    If Not ValidateExpiryDate() Then Exit Function
    If Not ValidateCargoClass() Then Exit Function
    If Not ValidateContactEmail() Then Exit Function
    If Not ValidateVesselName() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE EMEA_HULL_RATE SET HULL_REF = '" & Replace(txtHullRef.Text, "'", "''") & "' WHERE RATE_NO = '" & m_RateNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtRateNo_Change()
    m_Dirty = True
End Sub

Private Sub txtHullRef_Change()
    m_Dirty = True
End Sub

Private Sub txtPortOfDischarge_Change()
    m_Dirty = True
End Sub

Private Sub dtpExpiryDate_Change()
    m_Dirty = True
End Sub

Private Sub cboCargoClass_Change()
    m_Dirty = True
End Sub

Private Sub txtContactEmail_Change()
    m_Dirty = True
End Sub

Private Sub txtVesselName_Change()
    m_Dirty = True
End Sub

Private Function ValidateRateNo() As Boolean
    On Error GoTo ErrHandler
    ValidateRateNo = False
    If Len(Trim$(txtRateNo.Text)) = 0 Then
        MsgBox "Rate no is required.", vbExclamation, App.Title
        txtRateNo.SetFocus
        Exit Function
    End If
    If Len(txtRateNo.Text) > 12 Then
        MsgBox "Rate no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateRateNo = True
    Exit Function
ErrHandler:
    LogError "ValidateRateNo", Err.Number, Err.Description
    ValidateRateNo = False
End Function

Private Function ValidateHullRef() As Boolean
    On Error GoTo ErrHandler
    ValidateHullRef = False
    If Len(Trim$(txtHullRef.Text)) = 0 Then
        MsgBox "Hull ref is required.", vbExclamation, App.Title
        txtHullRef.SetFocus
        Exit Function
    End If
    If Len(txtHullRef.Text) > 12 Then
        MsgBox "Hull ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateHullRef = True
    Exit Function
ErrHandler:
    LogError "ValidateHullRef", Err.Number, Err.Description
    ValidateHullRef = False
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

Private Function ValidateExpiryDate() As Boolean
    On Error GoTo ErrHandler
    ValidateExpiryDate = False
    If Not IsDate(dtpExpiryDate.Text) Then
        MsgBox "Enter a valid date for expiry date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpExpiryDate.Text) < DateSerial(1992, 1, 1) Then
        MsgBox "Expiry date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateExpiryDate = True
    Exit Function
ErrHandler:
    LogError "ValidateExpiryDate", Err.Number, Err.Description
    ValidateExpiryDate = False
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

