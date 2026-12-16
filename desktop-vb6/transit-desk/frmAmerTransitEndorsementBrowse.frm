VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmAmerTransitEndorsementBrowse 
   Caption         =   "Amer Transit Endorsement"
   ClientHeight    =   6000
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   8100
   LinkTopic       =   "frmAmerTransitEndorsementBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   6000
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
      Width           =   3600
   End
   Begin VB.Label lblApprovedFlag 
      Caption         =   "Approved flag:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.CheckBox chkApprovedFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   1800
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
      Width           =   3600
   End
   Begin VB.Label lblLineCount 
      Caption         =   "Line count:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtLineCount 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   2400
   End
   Begin VB.Label lblPortOfLoading 
      Caption         =   "Port of loading:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtPortOfLoading 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   1800
   End
   Begin VB.Label lblTreatyRef 
      Caption         =   "Treaty ref:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtTreatyRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   3120
      Width           =   2400
   End
   Begin VB.Label lblCancelledFlag 
      Caption         =   "Cancelled flag:"
      Height          =   255
      Left            =   240
      Top             =   3600
      Width           =   1815
   End
   Begin VB.CheckBox chkCancelledFlag 
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3600
      Width           =   1800
   End
   Begin VB.Label lblCreatedTs 
      Caption         =   "Created ts:"
      Height          =   255
      Left            =   240
      Top             =   4080
      Width           =   1815
   End
   Begin VB.TextBox txtCreatedTs 
      Height          =   285
      Left            =   2160
      TabIndex        =   8
      Top             =   4080
      Width           =   2400
   End
   Begin VB.Label lblInsuredName 
      Caption         =   "Insured name:"
      Height          =   255
      Left            =   240
      Top             =   4560
      Width           =   1815
   End
   Begin VB.TextBox txtInsuredName 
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
Attribute VB_Name = "frmAmerTransitEndorsementBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_EndorsementNo As String
Private m_TransitRef As String
Private m_ApprovedFlag As String
Private m_CurrencyCode As String
Private m_LineCount As String
Private m_PortOfLoading As String
Private m_TreatyRef As String
Private m_CancelledFlag As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine archives amer transit endorsement for the nightly close
' Changed: 2011-08-19 TVO
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Amer Transit Endorsement - " & modSession.CurrentUser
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
    If Not ValidateTransitRef() Then Exit Function
    If Not ValidateApprovedFlag() Then Exit Function
    If Not ValidateCurrencyCode() Then Exit Function
    If Not ValidateLineCount() Then Exit Function
    If Not ValidatePortOfLoading() Then Exit Function
    If Not ValidateTreatyRef() Then Exit Function
    If Not ValidateCancelledFlag() Then Exit Function
    If Not ValidateCreatedTs() Then Exit Function
    If Not ValidateInsuredName() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE AMER_TRANSIT_ENDORSEMENT SET TRANSIT_REF = '" & Replace(txtTransitRef.Text, "'", "''") & "' WHERE ENDORSEMENT_NO = '" & m_EndorsementNo & "'"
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

Private Sub txtTransitRef_Change()
    m_Dirty = True
End Sub

Private Sub chkApprovedFlag_Change()
    m_Dirty = True
End Sub

Private Sub cboCurrencyCode_Change()
    m_Dirty = True
End Sub

Private Sub txtLineCount_Change()
    m_Dirty = True
End Sub

Private Sub txtPortOfLoading_Change()
    m_Dirty = True
End Sub

Private Sub txtTreatyRef_Change()
    m_Dirty = True
End Sub

Private Sub chkCancelledFlag_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedTs_Change()
    m_Dirty = True
End Sub

Private Sub txtInsuredName_Change()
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

Private Function ValidateTransitRef() As Boolean
    On Error GoTo ErrHandler
    ValidateTransitRef = False
    If Len(Trim$(txtTransitRef.Text)) = 0 Then
        MsgBox "Transit ref is required.", vbExclamation, App.Title
        txtTransitRef.SetFocus
        Exit Function
    End If
    If Len(txtTransitRef.Text) > 10 Then
        MsgBox "Transit ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateTransitRef = True
    Exit Function
ErrHandler:
    LogError "ValidateTransitRef", Err.Number, Err.Description
    ValidateTransitRef = False
End Function

Private Function ValidateApprovedFlag() As Boolean
    On Error GoTo ErrHandler
    ValidateApprovedFlag = False
    ' flag fields need no validation
    ValidateApprovedFlag = True
    Exit Function
ErrHandler:
    LogError "ValidateApprovedFlag", Err.Number, Err.Description
    ValidateApprovedFlag = False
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

Private Function ValidateLineCount() As Boolean
    On Error GoTo ErrHandler
    ValidateLineCount = False
    If Not IsNumeric(txtLineCount.Text) Then
        MsgBox "Line count must be a number.", vbExclamation
        txtLineCount.SetFocus
        Exit Function
    End If
    If CCur(txtLineCount.Text) < 0 Or CCur(txtLineCount.Text) > 99999 Then
        MsgBox "Line count is out of range.", vbExclamation
        Exit Function
    End If
    ValidateLineCount = True
    Exit Function
ErrHandler:
    LogError "ValidateLineCount", Err.Number, Err.Description
    ValidateLineCount = False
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

Private Function ValidateCancelledFlag() As Boolean
    On Error GoTo ErrHandler
    ValidateCancelledFlag = False
    ' flag fields need no validation
    ValidateCancelledFlag = True
    Exit Function
ErrHandler:
    LogError "ValidateCancelledFlag", Err.Number, Err.Description
    ValidateCancelledFlag = False
End Function

Private Function ValidateCreatedTs() As Boolean
    On Error GoTo ErrHandler
    ValidateCreatedTs = False
    If Not IsDate(txtCreatedTs.Text) Then
        MsgBox "Enter a valid date for created ts.", vbExclamation
        Exit Function
    End If
    If CDate(txtCreatedTs.Text) < DateSerial(2004, 1, 1) Then
        MsgBox "Created ts is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateCreatedTs = True
    Exit Function
ErrHandler:
    LogError "ValidateCreatedTs", Err.Number, Err.Description
    ValidateCreatedTs = False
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

