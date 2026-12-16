VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmApacTransitRateEdit 
   Caption         =   "Apac Transit Rate"
   ClientHeight    =   4080
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   6990
   LinkTopic       =   "frmApacTransitRateEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   4080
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
      Width           =   2400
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
      Width           =   2400
   End
   Begin VB.Label lblEffectiveDate 
      Caption         =   "Effective date:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox dtpEffectiveDate 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   3600
   End
   Begin VB.Label lblContactEmail 
      Caption         =   "Contact email:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtContactEmail 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   2400
   End
   Begin VB.Label lblPortOfDischarge 
      Caption         =   "Port of discharge:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtPortOfDischarge 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   1800
   End
   Begin VB.Label lblCountryCode 
      Caption         =   "Country code:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.ComboBox cboCountryCode 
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
Attribute VB_Name = "frmApacTransitRateEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_RateNo As String
Private m_TransitRef As String
Private m_EffectiveDate As String
Private m_ContactEmail As String
Private m_PortOfDischarge As String
Private m_CountryCode As String
Private m_PerilCode As String
Private m_SumInsured As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine allocates apac transit rate once the treaty year rolls over
' Changed: 2012-04-28 SJT
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Apac Transit Rate - " & modSession.CurrentUser
    FillCodeList cboCountryCode, "COUNTRY_CODE"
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
    If Not ValidateTransitRef() Then Exit Function
    If Not ValidateEffectiveDate() Then Exit Function
    If Not ValidateContactEmail() Then Exit Function
    If Not ValidatePortOfDischarge() Then Exit Function
    If Not ValidateCountryCode() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE APAC_TRANSIT_RATE SET TRANSIT_REF = '" & Replace(txtTransitRef.Text, "'", "''") & "' WHERE RATE_NO = '" & m_RateNo & "'"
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

Private Sub txtTransitRef_Change()
    m_Dirty = True
End Sub

Private Sub dtpEffectiveDate_Change()
    m_Dirty = True
End Sub

Private Sub txtContactEmail_Change()
    m_Dirty = True
End Sub

Private Sub txtPortOfDischarge_Change()
    m_Dirty = True
End Sub

Private Sub cboCountryCode_Change()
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

Private Function ValidateTransitRef() As Boolean
    On Error GoTo ErrHandler
    ValidateTransitRef = False
    If Len(Trim$(txtTransitRef.Text)) = 0 Then
        MsgBox "Transit ref is required.", vbExclamation, App.Title
        txtTransitRef.SetFocus
        Exit Function
    End If
    If Len(txtTransitRef.Text) > 12 Then
        MsgBox "Transit ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateTransitRef = True
    Exit Function
ErrHandler:
    LogError "ValidateTransitRef", Err.Number, Err.Description
    ValidateTransitRef = False
End Function

Private Function ValidateEffectiveDate() As Boolean
    On Error GoTo ErrHandler
    ValidateEffectiveDate = False
    If Not IsDate(dtpEffectiveDate.Text) Then
        MsgBox "Enter a valid date for effective date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpEffectiveDate.Text) < DateSerial(1988, 1, 1) Then
        MsgBox "Effective date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateEffectiveDate = True
    Exit Function
ErrHandler:
    LogError "ValidateEffectiveDate", Err.Number, Err.Description
    ValidateEffectiveDate = False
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

Private Function ValidateCountryCode() As Boolean
    On Error GoTo ErrHandler
    ValidateCountryCode = False
    If Len(Trim$(cboCountryCode.Text)) = 0 Then
        MsgBox "Country code is required.", vbExclamation, App.Title
        cboCountryCode.SetFocus
        Exit Function
    End If
    If Len(cboCountryCode.Text) > 2 Then
        MsgBox "Country code may not exceed 2 characters.", vbExclamation
        Exit Function
    End If
    ValidateCountryCode = True
    Exit Function
ErrHandler:
    LogError "ValidateCountryCode", Err.Number, Err.Description
    ValidateCountryCode = False
End Function

