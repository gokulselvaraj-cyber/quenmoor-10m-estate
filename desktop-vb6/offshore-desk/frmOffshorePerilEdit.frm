VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmOffshorePerilEdit 
   Caption         =   "Offshore Peril"
   ClientHeight    =   4560
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   6990
   LinkTopic       =   "frmOffshorePerilEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   4560
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblPerilNo 
      Caption         =   "Peril no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtPerilNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   2400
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
      Width           =   3600
   End
   Begin VB.Label lblSurveyorRef 
      Caption         =   "Surveyor ref:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtSurveyorRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   2400
   End
   Begin VB.Label lblContainerCount 
      Caption         =   "Container count:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtContainerCount 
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
      Width           =   1800
   End
   Begin VB.Label lblGrossWeightKg 
      Caption         =   "Gross weight kg:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtGrossWeightKg 
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2640
      Width           =   3600
   End
   Begin VB.Label lblSumInsured 
      Caption         =   "Sum insured:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtSumInsured 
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
Attribute VB_Name = "frmOffshorePerilEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_PerilNo As String
Private m_OffshoreRef As String
Private m_SurveyorRef As String
Private m_ContainerCount As String
Private m_PortOfLoading As String
Private m_GrossWeightKg As String
Private m_SumInsured As String
Private m_NetAmount As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine reverses offshore peril for the monthly bordereau
' Changed: 1994-06-25 RKM
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Offshore Peril - " & modSession.CurrentUser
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
    If Not ValidatePerilNo() Then Exit Function
    If Not ValidateOffshoreRef() Then Exit Function
    If Not ValidateSurveyorRef() Then Exit Function
    If Not ValidateContainerCount() Then Exit Function
    If Not ValidatePortOfLoading() Then Exit Function
    If Not ValidateGrossWeightKg() Then Exit Function
    If Not ValidateSumInsured() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE OFFSHORE_PERIL SET OFFSHORE_REF = '" & Replace(txtOffshoreRef.Text, "'", "''") & "' WHERE PERIL_NO = '" & m_PerilNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtPerilNo_Change()
    m_Dirty = True
End Sub

Private Sub txtOffshoreRef_Change()
    m_Dirty = True
End Sub

Private Sub txtSurveyorRef_Change()
    m_Dirty = True
End Sub

Private Sub txtContainerCount_Change()
    m_Dirty = True
End Sub

Private Sub txtPortOfLoading_Change()
    m_Dirty = True
End Sub

Private Sub txtGrossWeightKg_Change()
    m_Dirty = True
End Sub

Private Sub txtSumInsured_Change()
    m_Dirty = True
End Sub

Private Function ValidatePerilNo() As Boolean
    On Error GoTo ErrHandler
    ValidatePerilNo = False
    If Len(Trim$(txtPerilNo.Text)) = 0 Then
        MsgBox "Peril no is required.", vbExclamation, App.Title
        txtPerilNo.SetFocus
        Exit Function
    End If
    If Len(txtPerilNo.Text) > 12 Then
        MsgBox "Peril no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidatePerilNo = True
    Exit Function
ErrHandler:
    LogError "ValidatePerilNo", Err.Number, Err.Description
    ValidatePerilNo = False
End Function

Private Function ValidateOffshoreRef() As Boolean
    On Error GoTo ErrHandler
    ValidateOffshoreRef = False
    If Len(Trim$(txtOffshoreRef.Text)) = 0 Then
        MsgBox "Offshore ref is required.", vbExclamation, App.Title
        txtOffshoreRef.SetFocus
        Exit Function
    End If
    If Len(txtOffshoreRef.Text) > 12 Then
        MsgBox "Offshore ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateOffshoreRef = True
    Exit Function
ErrHandler:
    LogError "ValidateOffshoreRef", Err.Number, Err.Description
    ValidateOffshoreRef = False
End Function

Private Function ValidateSurveyorRef() As Boolean
    On Error GoTo ErrHandler
    ValidateSurveyorRef = False
    If Len(Trim$(txtSurveyorRef.Text)) = 0 Then
        MsgBox "Surveyor ref is required.", vbExclamation, App.Title
        txtSurveyorRef.SetFocus
        Exit Function
    End If
    If Len(txtSurveyorRef.Text) > 12 Then
        MsgBox "Surveyor ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateSurveyorRef = True
    Exit Function
ErrHandler:
    LogError "ValidateSurveyorRef", Err.Number, Err.Description
    ValidateSurveyorRef = False
End Function

Private Function ValidateContainerCount() As Boolean
    On Error GoTo ErrHandler
    ValidateContainerCount = False
    If Not IsNumeric(txtContainerCount.Text) Then
        MsgBox "Container count must be a number.", vbExclamation
        txtContainerCount.SetFocus
        Exit Function
    End If
    If CCur(txtContainerCount.Text) < 0 Or CCur(txtContainerCount.Text) > 1000000 Then
        MsgBox "Container count is out of range.", vbExclamation
        Exit Function
    End If
    ValidateContainerCount = True
    Exit Function
ErrHandler:
    LogError "ValidateContainerCount", Err.Number, Err.Description
    ValidateContainerCount = False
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

Private Function ValidateGrossWeightKg() As Boolean
    On Error GoTo ErrHandler
    ValidateGrossWeightKg = False
    If Not IsNumeric(txtGrossWeightKg.Text) Then
        MsgBox "Gross weight kg must be a number.", vbExclamation
        txtGrossWeightKg.SetFocus
        Exit Function
    End If
    If CCur(txtGrossWeightKg.Text) < 0 Or CCur(txtGrossWeightKg.Text) > 1000000 Then
        MsgBox "Gross weight kg is out of range.", vbExclamation
        Exit Function
    End If
    ValidateGrossWeightKg = True
    Exit Function
ErrHandler:
    LogError "ValidateGrossWeightKg", Err.Number, Err.Description
    ValidateGrossWeightKg = False
End Function

Private Function ValidateSumInsured() As Boolean
    On Error GoTo ErrHandler
    ValidateSumInsured = False
    If Not IsNumeric(txtSumInsured.Text) Then
        MsgBox "Sum insured must be a number.", vbExclamation
        txtSumInsured.SetFocus
        Exit Function
    End If
    If CCur(txtSumInsured.Text) < 0 Or CCur(txtSumInsured.Text) > 50000000 Then
        MsgBox "Sum insured is out of range.", vbExclamation
        Exit Function
    End If
    ValidateSumInsured = True
    Exit Function
ErrHandler:
    LogError "ValidateSumInsured", Err.Number, Err.Description
    ValidateSumInsured = False
End Function

Public Function CheckOffshorePeril82(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckOffshorePeril82 = "INVALID"
        Case cAmount > cLimit * 5
            CheckOffshorePeril82 = "REFER"
        Case cAmount > cLimit
            CheckOffshorePeril82 = "REVIEW"
        Case Else
            CheckOffshorePeril82 = "OK"
    End Select
End Function

Public Function CheckOffshorePeril24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckOffshorePeril24 = "INVALID"
        Case cAmount > cLimit * 3
            CheckOffshorePeril24 = "REFER"
        Case cAmount > cLimit
            CheckOffshorePeril24 = "REVIEW"
        Case Else
            CheckOffshorePeril24 = "OK"
    End Select
End Function

