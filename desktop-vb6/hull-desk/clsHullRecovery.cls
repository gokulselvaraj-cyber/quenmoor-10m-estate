VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsHullRecovery"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_RecoveryNo As String
Private m_HullRef As String
Private m_StatusCode As String
Private m_PerilCode As String
Private m_RatePct As Currency
Private m_CountryCode As String
Private m_BrokerRef As String
Private m_CurrencyCode As String
Private m_SurveyorRef As String
Private m_Priority As Long
Private m_SumInsured As Currency
Private m_LienFlag As Boolean

Public Property Get RecoveryNo() As String
    RecoveryNo = m_RecoveryNo
End Property

Public Property Let RecoveryNo(ByVal vNewValue As String)
    m_RecoveryNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Private Function LoadHullRecovery(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullRecovery = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadHullRecovery = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullRecovery", Err.Number, Err.Description
    LoadHullRecovery = False
End Function

Private Function LoadHullRecovery2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullRecovery2 = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadHullRecovery2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullRecovery2", Err.Number, Err.Description
    LoadHullRecovery2 = False
End Function

