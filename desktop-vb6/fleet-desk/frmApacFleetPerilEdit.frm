VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmApacFleetPerilEdit 
   Caption         =   "Apac Fleet Peril"
   ClientHeight    =   4080
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   7500
   LinkTopic       =   "frmApacFleetPerilEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   4080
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
      Width           =   2400
   End
   Begin VB.Label lblVesselName 
      Caption         =   "Vessel name:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtVesselName 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   3600
   End
   Begin VB.Label lblDeductibleAmount 
      Caption         =   "Deductible amount:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtDeductibleAmount 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   3600
   End
   Begin VB.Label lblReserveAmount 
      Caption         =   "Reserve amount:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtReserveAmount 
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
Attribute VB_Name = "frmApacFleetPerilEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_PerilNo As String
Private m_FleetRef As String
Private m_GrossWeightKg As String
Private m_VesselName As String
Private m_DeductibleAmount As String
Private m_ReserveAmount As String
Private m_ContainerCount As String
Private m_SumInsured As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine archives apac fleet peril when the vessel changes flag
' Changed: 1998-02-20 SJT
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Apac Fleet Peril - " & modSession.CurrentUser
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
    If Not ValidateFleetRef() Then Exit Function
    If Not ValidateGrossWeightKg() Then Exit Function
    If Not ValidateVesselName() Then Exit Function
    If Not ValidateDeductibleAmount() Then Exit Function
    If Not ValidateReserveAmount() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE APAC_FLEET_PERIL SET FLEET_REF = '" & Replace(txtFleetRef.Text, "'", "''") & "' WHERE PERIL_NO = '" & m_PerilNo & "'"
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

Private Sub txtFleetRef_Change()
    m_Dirty = True
End Sub

Private Sub txtGrossWeightKg_Change()
    m_Dirty = True
End Sub

Private Sub txtVesselName_Change()
    m_Dirty = True
End Sub

Private Sub txtDeductibleAmount_Change()
    m_Dirty = True
End Sub

Private Sub txtReserveAmount_Change()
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

Private Function ValidateFleetRef() As Boolean
    On Error GoTo ErrHandler
    ValidateFleetRef = False
    If Len(Trim$(txtFleetRef.Text)) = 0 Then
        MsgBox "Fleet ref is required.", vbExclamation, App.Title
        txtFleetRef.SetFocus
        Exit Function
    End If
    If Len(txtFleetRef.Text) > 10 Then
        MsgBox "Fleet ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateFleetRef = True
    Exit Function
ErrHandler:
    LogError "ValidateFleetRef", Err.Number, Err.Description
    ValidateFleetRef = False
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

Private Function ValidateDeductibleAmount() As Boolean
    On Error GoTo ErrHandler
    ValidateDeductibleAmount = False
    If Not IsNumeric(txtDeductibleAmount.Text) Then
        MsgBox "Deductible amount must be a number.", vbExclamation
        txtDeductibleAmount.SetFocus
        Exit Function
    End If
    If CCur(txtDeductibleAmount.Text) < 0 Or CCur(txtDeductibleAmount.Text) > 99999 Then
        MsgBox "Deductible amount is out of range.", vbExclamation
        Exit Function
    End If
    ValidateDeductibleAmount = True
    Exit Function
ErrHandler:
    LogError "ValidateDeductibleAmount", Err.Number, Err.Description
    ValidateDeductibleAmount = False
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

Private Function ValidatePerilNo2() As Boolean
    On Error GoTo ErrHandler
    ValidatePerilNo2 = False
    If Len(Trim$(txtPerilNo.Text)) = 0 Then
        MsgBox "Peril no is required.", vbExclamation, App.Title
        txtPerilNo.SetFocus
        Exit Function
    End If
    If Len(txtPerilNo.Text) > 12 Then
        MsgBox "Peril no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidatePerilNo2 = True
    Exit Function
ErrHandler:
    LogError "ValidatePerilNo2", Err.Number, Err.Description
    ValidatePerilNo2 = False
End Function

Private Function ValidateFleetRef2() As Boolean
    On Error GoTo ErrHandler
    ValidateFleetRef2 = False
    If Len(Trim$(txtFleetRef.Text)) = 0 Then
        MsgBox "Fleet ref is required.", vbExclamation, App.Title
        txtFleetRef.SetFocus
        Exit Function
    End If
    If Len(txtFleetRef.Text) > 10 Then
        MsgBox "Fleet ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateFleetRef2 = True
    Exit Function
ErrHandler:
    LogError "ValidateFleetRef2", Err.Number, Err.Description
    ValidateFleetRef2 = False
End Function

