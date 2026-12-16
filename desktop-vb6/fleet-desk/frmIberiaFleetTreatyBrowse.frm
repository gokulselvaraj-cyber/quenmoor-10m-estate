VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmIberiaFleetTreatyBrowse 
   Caption         =   "Iberia Fleet Treaty"
   ClientHeight    =   5040
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   6990
   LinkTopic       =   "frmIberiaFleetTreatyBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   5040
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblTreatyNo 
      Caption         =   "Treaty no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtTreatyNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   2400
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
      Width           =   3600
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
      Width           =   3600
   End
   Begin VB.Label lblQuantity 
      Caption         =   "Quantity:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtQuantity 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   2400
   End
   Begin VB.Label lblBrokerRef 
      Caption         =   "Broker ref:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtBrokerRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   3600
   End
   Begin VB.Label lblExpiryDate 
      Caption         =   "Expiry date:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox dtpExpiryDate 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   2400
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
      Width           =   3600
   End
   Begin VB.Label lblStatusCode 
      Caption         =   "Status code:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.ComboBox cboStatusCode 
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3600
      Width           =   1800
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
Attribute VB_Name = "frmIberiaFleetTreatyBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_TreatyNo As String
Private m_FleetRef As String
Private m_TreatyRef As String
Private m_Quantity As String
Private m_BrokerRef As String
Private m_ExpiryDate As String
Private m_Remarks As String
Private m_StatusCode As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine posts iberia fleet treaty so finance can reconcile
' Changed: 1999-05-14 HLP
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Iberia Fleet Treaty - " & modSession.CurrentUser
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
    If Not ValidateTreatyNo() Then Exit Function
    If Not ValidateFleetRef() Then Exit Function
    If Not ValidateTreatyRef() Then Exit Function
    If Not ValidateQuantity() Then Exit Function
    If Not ValidateBrokerRef() Then Exit Function
    If Not ValidateExpiryDate() Then Exit Function
    If Not ValidateRemarks() Then Exit Function
    If Not ValidateStatusCode() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE IBERIA_FLEET_TREATY SET FLEET_REF = '" & Replace(txtFleetRef.Text, "'", "''") & "' WHERE TREATY_NO = '" & m_TreatyNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtTreatyNo_Change()
    m_Dirty = True
End Sub

Private Sub txtFleetRef_Change()
    m_Dirty = True
End Sub

Private Sub txtTreatyRef_Change()
    m_Dirty = True
End Sub

Private Sub txtQuantity_Change()
    m_Dirty = True
End Sub

Private Sub txtBrokerRef_Change()
    m_Dirty = True
End Sub

Private Sub dtpExpiryDate_Change()
    m_Dirty = True
End Sub

Private Sub txtRemarks_Change()
    m_Dirty = True
End Sub

Private Sub cboStatusCode_Change()
    m_Dirty = True
End Sub

Private Function ValidateTreatyNo() As Boolean
    On Error GoTo ErrHandler
    ValidateTreatyNo = False
    If Len(Trim$(txtTreatyNo.Text)) = 0 Then
        MsgBox "Treaty no is required.", vbExclamation, App.Title
        txtTreatyNo.SetFocus
        Exit Function
    End If
    If Len(txtTreatyNo.Text) > 12 Then
        MsgBox "Treaty no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateTreatyNo = True
    Exit Function
ErrHandler:
    LogError "ValidateTreatyNo", Err.Number, Err.Description
    ValidateTreatyNo = False
End Function

Private Function ValidateFleetRef() As Boolean
    On Error GoTo ErrHandler
    ValidateFleetRef = False
    If Len(Trim$(txtFleetRef.Text)) = 0 Then
        MsgBox "Fleet ref is required.", vbExclamation, App.Title
        txtFleetRef.SetFocus
        Exit Function
    End If
    If Len(txtFleetRef.Text) > 12 Then
        MsgBox "Fleet ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateFleetRef = True
    Exit Function
ErrHandler:
    LogError "ValidateFleetRef", Err.Number, Err.Description
    ValidateFleetRef = False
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

Private Function ValidateQuantity() As Boolean
    On Error GoTo ErrHandler
    ValidateQuantity = False
    If Not IsNumeric(txtQuantity.Text) Then
        MsgBox "Quantity must be a number.", vbExclamation
        txtQuantity.SetFocus
        Exit Function
    End If
    If CCur(txtQuantity.Text) < 0 Or CCur(txtQuantity.Text) > 99999 Then
        MsgBox "Quantity is out of range.", vbExclamation
        Exit Function
    End If
    ValidateQuantity = True
    Exit Function
ErrHandler:
    LogError "ValidateQuantity", Err.Number, Err.Description
    ValidateQuantity = False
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

