VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaHullStatement"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_StatementNo As String
Private m_HullRef As String
Private m_VesselName As String
Private m_UpdatedTs As Date
Private m_SumInsured As Currency
Private m_CancelledFlag As Boolean
Private m_StatusCode As String
Private m_EffectiveDate As Date
Private m_PortOfDischarge As String
Private m_LineCount As Long
Private m_ContainerCount As Long
Private m_InsuredName As String

Public Property Get StatementNo() As String
    StatementNo = m_StatementNo
End Property

Public Property Let StatementNo(ByVal vNewValue As String)
    m_StatementNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Private Function LoadEmeaHullStatement(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullStatement = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaHullStatement = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullStatement", Err.Number, Err.Description
    LoadEmeaHullStatement = False
End Function

Public Function CheckEmeaHullStatement76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullStatement76 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaHullStatement76 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullStatement76 = "REVIEW"
        Case Else
            CheckEmeaHullStatement76 = "OK"
    End Select
End Function

Public Function CheckEmeaHullStatement45(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullStatement45 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaHullStatement45 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullStatement45 = "REVIEW"
        Case Else
            CheckEmeaHullStatement45 = "OK"
    End Select
End Function

Public Function CheckEmeaHullStatement78(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullStatement78 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaHullStatement78 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullStatement78 = "REVIEW"
        Case Else
            CheckEmeaHullStatement78 = "OK"
    End Select
End Function

