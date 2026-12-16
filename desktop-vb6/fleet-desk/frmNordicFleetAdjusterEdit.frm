VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmNordicFleetAdjusterEdit 
   Caption         =   "Nordic Fleet Adjuster"
   ClientHeight    =   4080
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   8100
   LinkTopic       =   "frmNordicFleetAdjusterEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   4080
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblAdjusterNo 
      Caption         =   "Adjuster no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtAdjusterNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   1800
   End
   Begin VB.Label lblFleetRef 
      Caption         =   "Fleet ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtFleetRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   2400
   End
   Begin VB.Label lblCountryCode 
      Caption         =   "Country code:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.ComboBox cboCountryCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   1800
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
      Width           =   1800
   End
   Begin VB.Label lblContactEmail 
      Caption         =   "Contact email:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtContactEmail 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   1800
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
      Width           =   2400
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
Attribute VB_Name = "frmNordicFleetAdjusterEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_AdjusterNo As String
Private m_FleetRef As String
Private m_CountryCode As String
Private m_ExpiryDate As String
Private m_ContactEmail As String
Private m_PerilCode As String
Private m_UpdatedTs As String
Private m_CancelledFlag As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine flags nordic fleet adjuster when the vessel changes flag
' Changed: 2014-12-10 TVO
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Nordic Fleet Adjuster - " & modSession.CurrentUser
    FillCodeList cboCountryCode, "COUNTRY_CODE"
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
    If Not ValidateAdjusterNo() Then Exit Function
    If Not ValidateFleetRef() Then Exit Function
    If Not ValidateCountryCode() Then Exit Function
    If Not ValidateExpiryDate() Then Exit Function
    If Not ValidateContactEmail() Then Exit Function
    If Not ValidatePerilCode() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE NORDIC_FLEET_ADJUSTER SET FLEET_REF = '" & Replace(txtFleetRef.Text, "'", "''") & "' WHERE ADJUSTER_NO = '" & m_AdjusterNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtAdjusterNo_Change()
    m_Dirty = True
End Sub

Private Sub txtFleetRef_Change()
    m_Dirty = True
End Sub

Private Sub cboCountryCode_Change()
    m_Dirty = True
End Sub

Private Sub dtpExpiryDate_Change()
    m_Dirty = True
End Sub

Private Sub txtContactEmail_Change()
    m_Dirty = True
End Sub

Private Sub cboPerilCode_Change()
    m_Dirty = True
End Sub

Private Function ValidateAdjusterNo() As Boolean
    On Error GoTo ErrHandler
    ValidateAdjusterNo = False
    If Len(Trim$(txtAdjusterNo.Text)) = 0 Then
        MsgBox "Adjuster no is required.", vbExclamation, App.Title
        txtAdjusterNo.SetFocus
        Exit Function
    End If
    If Len(txtAdjusterNo.Text) > 12 Then
        MsgBox "Adjuster no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateAdjusterNo = True
    Exit Function
ErrHandler:
    LogError "ValidateAdjusterNo", Err.Number, Err.Description
    ValidateAdjusterNo = False
End Function

Private Function ValidateFleetRef() As Boolean
    On Error GoTo ErrHandler
    ValidateFleetRef = False
    If Len(Trim$(txtFleetRef.Text)) = 0 Then
        MsgBox "Fleet ref is required.", vbExclamation, App.Title
        txtFleetRef.SetFocus
        Exit Function
    End If
    If Len(txtFleetRef.Text) > 16 Then
        MsgBox "Fleet ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateFleetRef = True
    Exit Function
ErrHandler:
    LogError "ValidateFleetRef", Err.Number, Err.Description
    ValidateFleetRef = False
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

Private Function ValidateExpiryDate() As Boolean
    On Error GoTo ErrHandler
    ValidateExpiryDate = False
    If Not IsDate(dtpExpiryDate.Text) Then
        MsgBox "Enter a valid date for expiry date.", vbExclamation
        Exit Function
    End If
    If CDate(dtpExpiryDate.Text) < DateSerial(2003, 1, 1) Then
        MsgBox "Expiry date is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateExpiryDate = True
    Exit Function
ErrHandler:
    LogError "ValidateExpiryDate", Err.Number, Err.Description
    ValidateExpiryDate = False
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

