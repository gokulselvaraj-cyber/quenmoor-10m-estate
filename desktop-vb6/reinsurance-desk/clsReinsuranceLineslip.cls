VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsReinsuranceLineslip"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_LineslipNo As String
Private m_ReinsuranceRef As String
Private m_BrokerRef As String
Private m_TaxAmount As Currency
Private m_Priority As Long
Private m_CreatedTs As Date
Private m_LineCount As Long
Private m_CurrencyCode As String
Private m_UpdatedTs As Date
Private m_CountryCode As String
Private m_SurveyorRef As String

Public Property Get LineslipNo() As String
    LineslipNo = m_LineslipNo
End Property

Public Property Let LineslipNo(ByVal vNewValue As String)
    m_LineslipNo = vNewValue
End Property

Public Property Get ReinsuranceRef() As String
    ReinsuranceRef = m_ReinsuranceRef
End Property

Public Property Let ReinsuranceRef(ByVal vNewValue As String)
    m_ReinsuranceRef = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Function CheckReinsuranceLineslip53(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceLineslip53 = "INVALID"
        Case cAmount > cLimit * 3
            CheckReinsuranceLineslip53 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceLineslip53 = "REVIEW"
        Case Else
            CheckReinsuranceLineslip53 = "OK"
    End Select
End Function

Private Function LoadReinsuranceLineslip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceLineslip = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadReinsuranceLineslip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceLineslip", Err.Number, Err.Description
    LoadReinsuranceLineslip = False
End Function

Public Function CheckReinsuranceLineslip77(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceLineslip77 = "INVALID"
        Case cAmount > cLimit * 3
            CheckReinsuranceLineslip77 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceLineslip77 = "REVIEW"
        Case Else
            CheckReinsuranceLineslip77 = "OK"
    End Select
End Function

Private Function LoadReinsuranceLineslip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceLineslip2 = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadReinsuranceLineslip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceLineslip2", Err.Number, Err.Description
    LoadReinsuranceLineslip2 = False
End Function

Private Function LoadReinsuranceLineslip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceLineslip3 = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadReinsuranceLineslip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceLineslip3", Err.Number, Err.Description
    LoadReinsuranceLineslip3 = False
End Function

