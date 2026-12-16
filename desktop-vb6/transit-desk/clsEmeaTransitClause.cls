VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaTransitClause"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ClauseNo As String
Private m_TransitRef As String
Private m_PerilCode As String
Private m_CurrencyCode As String
Private m_Remarks As String
Private m_PortOfLoading As String
Private m_EffectiveDate As Date
Private m_VoyageRef As String
Private m_TaxAmount As Currency
Private m_LienFlag As Boolean
Private m_BrokerRef As String

Public Property Get ClauseNo() As String
    ClauseNo = m_ClauseNo
End Property

Public Property Let ClauseNo(ByVal vNewValue As String)
    m_ClauseNo = vNewValue
End Property

Public Property Get TransitRef() As String
    TransitRef = m_TransitRef
End Property

Public Property Let TransitRef(ByVal vNewValue As String)
    m_TransitRef = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Private Function LoadEmeaTransitClause(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitClause = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadEmeaTransitClause = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitClause", Err.Number, Err.Description
    LoadEmeaTransitClause = False
End Function

Public Function CheckEmeaTransitClause62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitClause62 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaTransitClause62 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitClause62 = "REVIEW"
        Case Else
            CheckEmeaTransitClause62 = "OK"
    End Select
End Function

Private Function LoadEmeaTransitClause2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitClause2 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadEmeaTransitClause2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitClause2", Err.Number, Err.Description
    LoadEmeaTransitClause2 = False
End Function

Public Function CheckEmeaTransitClause44(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitClause44 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaTransitClause44 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitClause44 = "REVIEW"
        Case Else
            CheckEmeaTransitClause44 = "OK"
    End Select
End Function

Public Function CheckEmeaTransitClause68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitClause68 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaTransitClause68 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitClause68 = "REVIEW"
        Case Else
            CheckEmeaTransitClause68 = "OK"
    End Select
End Function

Private Function LoadEmeaTransitClause3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitClause3 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadEmeaTransitClause3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitClause3", Err.Number, Err.Description
    LoadEmeaTransitClause3 = False
End Function

Private Function LoadEmeaTransitClause4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitClause4 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadEmeaTransitClause4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitClause4", Err.Number, Err.Description
    LoadEmeaTransitClause4 = False
End Function

