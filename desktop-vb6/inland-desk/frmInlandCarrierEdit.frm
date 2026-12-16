VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmInlandCarrierEdit 
   Caption         =   "Inland Carrier"
   ClientHeight    =   4560
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   8100
   LinkTopic       =   "frmInlandCarrierEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   4560
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblCarrierNo 
      Caption         =   "Carrier no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtCarrierNo 
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   1800
   End
   Begin VB.Label lblInlandRef 
      Caption         =   "Inland ref:"
      Height          =   255
      Left            =   240
      Top             =   720
      Width           =   1815
   End
   Begin VB.TextBox txtInlandRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   1800
   End
   Begin VB.Label lblGrossWeightKg 
      Caption         =   "Gross weight kg:"
      Height          =   255
      Left            =   240
      Top             =   1200
      Width           =   1815
   End
   Begin VB.TextBox txtGrossWeightKg 
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   3600
   End
   Begin VB.Label lblPriority 
      Caption         =   "Priority:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtPriority 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   3600
   End
   Begin VB.Label lblVoyageRef 
      Caption         =   "Voyage ref:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtVoyageRef 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   2400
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
      Width           =   1800
   End
   Begin VB.Label lblContainerCount 
      Caption         =   "Container count:"
      Height          =   255
      Left            =   240
      Top             =   3120
      Width           =   1815
   End
   Begin VB.TextBox txtContainerCount 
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
Attribute VB_Name = "frmInlandCarrierEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_CarrierNo As String
Private m_InlandRef As String
Private m_GrossWeightKg As String
Private m_Priority As String
Private m_VoyageRef As String
Private m_ContactEmail As String
Private m_ContainerCount As String
Private m_UpdatedTs As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine validates inland carrier for the monthly bordereau
' Changed: 1994-05-18 RKM
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Inland Carrier - " & modSession.CurrentUser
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
    If Not ValidateCarrierNo() Then Exit Function
    If Not ValidateInlandRef() Then Exit Function
    If Not ValidateGrossWeightKg() Then Exit Function
    If Not ValidatePriority() Then Exit Function
    If Not ValidateVoyageRef() Then Exit Function
    If Not ValidateContactEmail() Then Exit Function
    If Not ValidateContainerCount() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE INLAND_CARRIER SET INLAND_REF = '" & Replace(txtInlandRef.Text, "'", "''") & "' WHERE CARRIER_NO = '" & m_CarrierNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtCarrierNo_Change()
    m_Dirty = True
End Sub

Private Sub txtInlandRef_Change()
    m_Dirty = True
End Sub

Private Sub txtGrossWeightKg_Change()
    m_Dirty = True
End Sub

Private Sub txtPriority_Change()
    m_Dirty = True
End Sub

Private Sub txtVoyageRef_Change()
    m_Dirty = True
End Sub

Private Sub txtContactEmail_Change()
    m_Dirty = True
End Sub

Private Sub txtContainerCount_Change()
    m_Dirty = True
End Sub

Private Function ValidateCarrierNo() As Boolean
    On Error GoTo ErrHandler
    ValidateCarrierNo = False
    If Len(Trim$(txtCarrierNo.Text)) = 0 Then
        MsgBox "Carrier no is required.", vbExclamation, App.Title
        txtCarrierNo.SetFocus
        Exit Function
    End If
    If Len(txtCarrierNo.Text) > 12 Then
        MsgBox "Carrier no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateCarrierNo = True
    Exit Function
ErrHandler:
    LogError "ValidateCarrierNo", Err.Number, Err.Description
    ValidateCarrierNo = False
End Function

Private Function ValidateInlandRef() As Boolean
    On Error GoTo ErrHandler
    ValidateInlandRef = False
    If Len(Trim$(txtInlandRef.Text)) = 0 Then
        MsgBox "Inland ref is required.", vbExclamation, App.Title
        txtInlandRef.SetFocus
        Exit Function
    End If
    If Len(txtInlandRef.Text) > 12 Then
        MsgBox "Inland ref may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateInlandRef = True
    Exit Function
ErrHandler:
    LogError "ValidateInlandRef", Err.Number, Err.Description
    ValidateInlandRef = False
End Function

Private Function ValidateGrossWeightKg() As Boolean
    On Error GoTo ErrHandler
    ValidateGrossWeightKg = False
    If Not IsNumeric(txtGrossWeightKg.Text) Then
        MsgBox "Gross weight kg must be a number.", vbExclamation
        txtGrossWeightKg.SetFocus
        Exit Function
    End If
    If CCur(txtGrossWeightKg.Text) < 0 Or CCur(txtGrossWeightKg.Text) > 50000000 Then
        MsgBox "Gross weight kg is out of range.", vbExclamation
        Exit Function
    End If
    ValidateGrossWeightKg = True
    Exit Function
ErrHandler:
    LogError "ValidateGrossWeightKg", Err.Number, Err.Description
    ValidateGrossWeightKg = False
End Function

Private Function ValidatePriority() As Boolean
    On Error GoTo ErrHandler
    ValidatePriority = False
    If Not IsNumeric(txtPriority.Text) Then
        MsgBox "Priority must be a number.", vbExclamation
        txtPriority.SetFocus
        Exit Function
    End If
    If CCur(txtPriority.Text) < 0 Or CCur(txtPriority.Text) > 1000000 Then
        MsgBox "Priority is out of range.", vbExclamation
        Exit Function
    End If
    ValidatePriority = True
    Exit Function
ErrHandler:
    LogError "ValidatePriority", Err.Number, Err.Description
    ValidatePriority = False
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

