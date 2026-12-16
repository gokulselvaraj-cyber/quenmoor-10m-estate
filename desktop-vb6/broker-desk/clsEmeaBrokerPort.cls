VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaBrokerPort"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PortNo As String
Private m_BrokerRef As String
Private m_InsuredName As String
Private m_ReserveAmount As Currency
Private m_EffectiveDate As Date
Private m_LineCount As Long
Private m_CreatedTs As Date
Private m_Priority As Long
Private m_CancelledFlag As Boolean
Private m_CreatedBy As String
Private m_NetAmount As Currency
Private m_PortOfLoading As String
Private m_ApprovedFlag As Boolean

Public Property Get PortNo() As String
    PortNo = m_PortNo
End Property

Public Property Let PortNo(ByVal vNewValue As String)
    m_PortNo = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Private Function LoadEmeaBrokerPort(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_BROKER_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaBrokerPort = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadEmeaBrokerPort = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaBrokerPort", Err.Number, Err.Description
    LoadEmeaBrokerPort = False
End Function

Private Function LoadEmeaBrokerPort2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_BROKER_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaBrokerPort2 = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadEmeaBrokerPort2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaBrokerPort2", Err.Number, Err.Description
    LoadEmeaBrokerPort2 = False
End Function

Private Function LoadEmeaBrokerPort3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_BROKER_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaBrokerPort3 = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadEmeaBrokerPort3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaBrokerPort3", Err.Number, Err.Description
    LoadEmeaBrokerPort3 = False
End Function

