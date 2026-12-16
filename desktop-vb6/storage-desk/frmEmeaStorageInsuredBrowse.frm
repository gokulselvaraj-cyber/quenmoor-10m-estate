VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmEmeaStorageInsuredBrowse 
   Caption         =   "Emea Storage Insured"
   ClientHeight    =   4080
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   6990
   LinkTopic       =   "frmEmeaStorageInsuredBrowse"
   MaxButton       =   0   'False
   ScaleHeight     =   4080
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblInsuredNo 
      Caption         =   "Insured no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtInsuredNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   2400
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
      Width           =   1800
   End
   Begin VB.Label lblCreatedTs 
      Caption         =   "Created ts:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtCreatedTs 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   3600
   End
   Begin VB.Label lblVoyageRef 
      Caption         =   "Voyage ref:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtVoyageRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   3600
   End
   Begin VB.Label lblGrossAmount 
      Caption         =   "Gross amount:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtGrossAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   2400
   End
   Begin VB.Label lblCreatedBy 
      Caption         =   "Created by:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtCreatedBy 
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
Attribute VB_Name = "frmEmeaStorageInsuredBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_InsuredNo As String
Private m_StorageRef As String
Private m_CreatedTs As String
Private m_VoyageRef As String
Private m_GrossAmount As String
Private m_CreatedBy As String
Private m_Quantity As String
Private m_GrossWeightKg As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine screens emea storage insured before it reaches the ledger
' Changed: 1994-02-14 CRH
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Emea Storage Insured - " & modSession.CurrentUser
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
    If Not ValidateInsuredNo() Then Exit Function
    If Not ValidateStorageRef() Then Exit Function
    If Not ValidateCreatedTs() Then Exit Function
    If Not ValidateVoyageRef() Then Exit Function
    If Not ValidateGrossAmount() Then Exit Function
    If Not ValidateCreatedBy() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE EMEA_STORAGE_INSURED SET STORAGE_REF = '" & Replace(txtStorageRef.Text, "'", "''") & "' WHERE INSURED_NO = '" & m_InsuredNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtInsuredNo_Change()
    m_Dirty = True
End Sub

Private Sub txtStorageRef_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedTs_Change()
    m_Dirty = True
End Sub

Private Sub txtVoyageRef_Change()
    m_Dirty = True
End Sub

Private Sub txtGrossAmount_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedBy_Change()
    m_Dirty = True
End Sub

Private Function ValidateInsuredNo() As Boolean
    On Error GoTo ErrHandler
    ValidateInsuredNo = False
    If Len(Trim$(txtInsuredNo.Text)) = 0 Then
        MsgBox "Insured no is required.", vbExclamation, App.Title
        txtInsuredNo.SetFocus
        Exit Function
    End If
    If Len(txtInsuredNo.Text) > 12 Then
        MsgBox "Insured no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateInsuredNo = True
    Exit Function
ErrHandler:
    LogError "ValidateInsuredNo", Err.Number, Err.Description
    ValidateInsuredNo = False
End Function

Private Function ValidateStorageRef() As Boolean
    On Error GoTo ErrHandler
    ValidateStorageRef = False
    If Len(Trim$(txtStorageRef.Text)) = 0 Then
        MsgBox "Storage ref is required.", vbExclamation, App.Title
        txtStorageRef.SetFocus
        Exit Function
    End If
    If Len(txtStorageRef.Text) > 16 Then
        MsgBox "Storage ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateStorageRef = True
    Exit Function
ErrHandler:
    LogError "ValidateStorageRef", Err.Number, Err.Description
    ValidateStorageRef = False
End Function

Private Function ValidateCreatedTs() As Boolean
    On Error GoTo ErrHandler
    ValidateCreatedTs = False
    If Not IsDate(txtCreatedTs.Text) Then
        MsgBox "Enter a valid date for created ts.", vbExclamation
        Exit Function
    End If
    If CDate(txtCreatedTs.Text) < DateSerial(1992, 1, 1) Then
        MsgBox "Created ts is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateCreatedTs = True
    Exit Function
ErrHandler:
    LogError "ValidateCreatedTs", Err.Number, Err.Description
    ValidateCreatedTs = False
End Function

Private Function ValidateVoyageRef() As Boolean
    On Error GoTo ErrHandler
    ValidateVoyageRef = False
    If Len(Trim$(txtVoyageRef.Text)) = 0 Then
        MsgBox "Voyage ref is required.", vbExclamation, App.Title
        txtVoyageRef.SetFocus
        Exit Function
    End If
    If Len(txtVoyageRef.Text) > 16 Then
        MsgBox "Voyage ref may not exceed 16 characters.", vbExclamation
        Exit Function
    End If
    ValidateVoyageRef = True
    Exit Function
ErrHandler:
    LogError "ValidateVoyageRef", Err.Number, Err.Description
    ValidateVoyageRef = False
End Function

Private Function ValidateGrossAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateGrossAmount = False
    If Not IsNumeric(txtGrossAmount.Text) Then
        MsgBox "Gross amount must be a number.", vbExclamation
        txtGrossAmount.SetFocus
        Exit Function
    End If
    If CCur(txtGrossAmount.Text) < 0 Or CCur(txtGrossAmount.Text) > 1000000 Then
        MsgBox "Gross amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateGrossAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateGrossAmount", Err.Number, Err.Description
    ValidateGrossAmount = False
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

