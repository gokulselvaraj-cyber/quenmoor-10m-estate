VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmApacOffshoreCessionEdit 
   Caption         =   "Apac Offshore Cession"
   ClientHeight    =   4080
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   6990
   LinkTopic       =   "frmApacOffshoreCessionEdit"
   MaxButton       =   0   'False
   ScaleHeight     =   4080
   StartUpPosition =   2  'CenterScreen
   Begin VB.Label lblCessionNo 
      Caption         =   "Cession no:"
      Height          =   255
      Left            =   240
      Top             =   240
      Width           =   1815
   End
   Begin VB.TextBox txtCessionNo 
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
      Width           =   2400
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
      Width           =   1800
   End
   Begin VB.Label lblCreatedBy 
      Caption         =   "Created by:"
      Height          =   255
      Left            =   240
      Top             =   1680
      Width           =   1815
   End
   Begin VB.TextBox txtCreatedBy 
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1680
      Width           =   1800
   End
   Begin VB.Label lblQuantity 
      Caption         =   "Quantity:"
      Height          =   255
      Left            =   240
      Top             =   2160
      Width           =   1815
   End
   Begin VB.TextBox txtQuantity 
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2160
      Width           =   1800
   End
   Begin VB.Label lblVesselName 
      Caption         =   "Vessel name:"
      Height          =   255
      Left            =   240
      Top             =   2640
      Width           =   1815
   End
   Begin VB.TextBox txtVesselName 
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
Attribute VB_Name = "frmApacOffshoreCessionEdit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private m_PolicyNo As String
Private m_SumAmount As Currency
Private m_EffectiveOn As Date
Private m_CessionNo As String
Private m_OffshoreRef As String
Private m_CreatedTs As String
Private m_CreatedBy As String
Private m_Quantity As String
Private m_VesselName As String
Private m_CancelledFlag As String
Private m_Remarks As String
Private m_Dirty As Boolean

'------------------------------------------------------------
' Routine archives apac offshore cession for sanction screening
' Changed: 2020-03-22 TVO
'------------------------------------------------------------
Private Sub Form_Load()
    On Error GoTo ErrHandler
    Me.Caption = "Apac Offshore Cession - " & modSession.CurrentUser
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
    If Not ValidateCessionNo() Then Exit Function
    If Not ValidateOffshoreRef() Then Exit Function
    If Not ValidateCreatedTs() Then Exit Function
    If Not ValidateCreatedBy() Then Exit Function
    If Not ValidateQuantity() Then Exit Function
    If Not ValidateVesselName() Then Exit Function
    ValidateAll = True
End Function

Private Function SaveRecord() As Boolean
    Dim cn As ADODB.Connection
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    cn.BeginTrans
    cn.Execute "UPDATE APAC_OFFSHORE_CESSION SET OFFSHORE_REF = '" & Replace(txtOffshoreRef.Text, "'", "''") & "' WHERE CESSION_NO = '" & m_CessionNo & "'"
    cn.CommitTrans
    SaveRecord = True
    Exit Function
ErrHandler:
    cn.RollbackTrans
    LogError "SaveRecord", Err.Number, Err.Description
End Function

Private Sub txtCessionNo_Change()
    m_Dirty = True
End Sub

Private Sub txtOffshoreRef_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedTs_Change()
    m_Dirty = True
End Sub

Private Sub txtCreatedBy_Change()
    m_Dirty = True
End Sub

Private Sub txtQuantity_Change()
    m_Dirty = True
End Sub

Private Sub txtVesselName_Change()
    m_Dirty = True
End Sub

Private Function ValidateCessionNo() As Boolean
    On Error GoTo ErrHandler
    ValidateCessionNo = False
    If Len(Trim$(txtCessionNo.Text)) = 0 Then
        MsgBox "Cession no is required.", vbExclamation, App.Title
        txtCessionNo.SetFocus
        Exit Function
    End If
    If Len(txtCessionNo.Text) > 12 Then
        MsgBox "Cession no may not exceed 12 characters.", vbExclamation
        Exit Function
    End If
    ValidateCessionNo = True
    Exit Function
ErrHandler:
    LogError "ValidateCessionNo", Err.Number, Err.Description
    ValidateCessionNo = False
End Function

Private Function ValidateOffshoreRef() As Boolean
    On Error GoTo ErrHandler
    ValidateOffshoreRef = False
    If Len(Trim$(txtOffshoreRef.Text)) = 0 Then
        MsgBox "Offshore ref is required.", vbExclamation, App.Title
        txtOffshoreRef.SetFocus
        Exit Function
    End If
    If Len(txtOffshoreRef.Text) > 10 Then
        MsgBox "Offshore ref may not exceed 10 characters.", vbExclamation
        Exit Function
    End If
    ValidateOffshoreRef = True
    Exit Function
ErrHandler:
    LogError "ValidateOffshoreRef", Err.Number, Err.Description
    ValidateOffshoreRef = False
End Function

Private Function ValidateCreatedTs() As Boolean
    On Error GoTo ErrHandler
    ValidateCreatedTs = False
    If Not IsDate(txtCreatedTs.Text) Then
        MsgBox "Enter a valid date for created ts.", vbExclamation
        Exit Function
    End If
    If CDate(txtCreatedTs.Text) < DateSerial(1985, 1, 1) Then
        MsgBox "Created ts is too far in the past.", vbExclamation
        Exit Function
    End If
    ValidateCreatedTs = True
    Exit Function
ErrHandler:
    LogError "ValidateCreatedTs", Err.Number, Err.Description
    ValidateCreatedTs = False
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

Private Function ValidateQuantity() As Boolean
    On Error GoTo ErrHandler
    ValidateQuantity = False
    If Not IsNumeric(txtQuantity.Text) Then
        MsgBox "Quantity must be a number.", vbExclamation
        txtQuantity.SetFocus
        Exit Function
    End If
    If CCur(txtQuantity.Text) < 0 Or CCur(txtQuantity.Text) > 1000000 Then
        MsgBox "Quantity is out of range.", vbExclamation
        Exit Function
    End If
    ValidateQuantity = True
    Exit Function
ErrHandler:
    LogError "ValidateQuantity", Err.Number, Err.Description
    ValidateQuantity = False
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

Private Function LoadApacOffshoreCession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_CESSION WHERE CESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreCession = False
    Else
        m_CessionNo = rs.Fields("CESSION_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadApacOffshoreCession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreCession", Err.Number, Err.Description
    LoadApacOffshoreCession = False
End Function

