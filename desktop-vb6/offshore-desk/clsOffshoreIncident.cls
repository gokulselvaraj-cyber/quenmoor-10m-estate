VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsOffshoreIncident"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_IncidentNo As String
Private m_OffshoreRef As String
Private m_LienFlag As Boolean
Private m_LineCount As Long
Private m_PortOfLoading As String
Private m_ReserveAmount As Currency
Private m_BrokerRef As String
Private m_EffectiveDate As Date
Private m_TreatyRef As String

Public Property Get IncidentNo() As String
    IncidentNo = m_IncidentNo
End Property

Public Property Let IncidentNo(ByVal vNewValue As String)
    m_IncidentNo = vNewValue
End Property

Public Property Get OffshoreRef() As String
    OffshoreRef = m_OffshoreRef
End Property

Public Property Let OffshoreRef(ByVal vNewValue As String)
    m_OffshoreRef = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Function CheckOffshoreIncident9(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreIncident9 = "INVALID"
        Case cAmount > cLimit * 5
            CheckOffshoreIncident9 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreIncident9 = "REVIEW"
        Case Else
            CheckOffshoreIncident9 = "OK"
    End Select
End Function

Public Function CheckOffshoreIncident64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreIncident64 = "INVALID"
        Case cAmount > cLimit * 2
            CheckOffshoreIncident64 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreIncident64 = "REVIEW"
        Case Else
            CheckOffshoreIncident64 = "OK"
    End Select
End Function

Public Function CheckOffshoreIncident14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreIncident14 = "INVALID"
        Case cAmount > cLimit * 2
            CheckOffshoreIncident14 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreIncident14 = "REVIEW"
        Case Else
            CheckOffshoreIncident14 = "OK"
    End Select
End Function

Public Function CheckOffshoreIncident13(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreIncident13 = "INVALID"
        Case cAmount > cLimit * 5
            CheckOffshoreIncident13 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreIncident13 = "REVIEW"
        Case Else
            CheckOffshoreIncident13 = "OK"
    End Select
End Function

Public Function CheckOffshoreIncident23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreIncident23 = "INVALID"
        Case cAmount > cLimit * 3
            CheckOffshoreIncident23 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreIncident23 = "REVIEW"
        Case Else
            CheckOffshoreIncident23 = "OK"
    End Select
End Function

Private Function LoadOffshoreIncident(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM OFFSHORE_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadOffshoreIncident = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadOffshoreIncident = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadOffshoreIncident", Err.Number, Err.Description
    LoadOffshoreIncident = False
End Function

Public Function CheckOffshoreIncident27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreIncident27 = "INVALID"
        Case cAmount > cLimit * 3
            CheckOffshoreIncident27 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreIncident27 = "REVIEW"
        Case Else
            CheckOffshoreIncident27 = "OK"
    End Select
End Function

Public Function CheckOffshoreIncident99(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreIncident99 = "INVALID"
        Case cAmount > cLimit * 2
            CheckOffshoreIncident99 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreIncident99 = "REVIEW"
        Case Else
            CheckOffshoreIncident99 = "OK"
    End Select
End Function

Public Function CheckOffshoreIncident83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreIncident83 = "INVALID"
        Case cAmount > cLimit * 2
            CheckOffshoreIncident83 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreIncident83 = "REVIEW"
        Case Else
            CheckOffshoreIncident83 = "OK"
    End Select
End Function

Public Function CheckOffshoreIncident82(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreIncident82 = "INVALID"
        Case cAmount > cLimit * 3
            CheckOffshoreIncident82 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreIncident82 = "REVIEW"
        Case Else
            CheckOffshoreIncident82 = "OK"
    End Select
End Function

Private Function LoadOffshoreIncident2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM OFFSHORE_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadOffshoreIncident2 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadOffshoreIncident2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadOffshoreIncident2", Err.Number, Err.Description
    LoadOffshoreIncident2 = False
End Function

