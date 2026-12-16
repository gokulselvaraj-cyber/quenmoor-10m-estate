VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacInlandPremium"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PremiumNo As String
Private m_InlandRef As String
Private m_ReserveAmount As Currency
Private m_CreatedTs As Date
Private m_CountryCode As String
Private m_CreatedBy As String
Private m_TreatyRef As String
Private m_BrokerRef As String
Private m_SumInsured As Currency

Public Property Get PremiumNo() As String
    PremiumNo = m_PremiumNo
End Property

Public Property Let PremiumNo(ByVal vNewValue As String)
    m_PremiumNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Private Function LoadApacInlandPremium(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandPremium = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadApacInlandPremium = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandPremium", Err.Number, Err.Description
    LoadApacInlandPremium = False
End Function

Public Function CheckApacInlandPremium57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandPremium57 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacInlandPremium57 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandPremium57 = "REVIEW"
        Case Else
            CheckApacInlandPremium57 = "OK"
    End Select
End Function

Public Function CheckApacInlandPremium42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandPremium42 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacInlandPremium42 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandPremium42 = "REVIEW"
        Case Else
            CheckApacInlandPremium42 = "OK"
    End Select
End Function

Public Function CheckApacInlandPremium27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandPremium27 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacInlandPremium27 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandPremium27 = "REVIEW"
        Case Else
            CheckApacInlandPremium27 = "OK"
    End Select
End Function

Public Function CheckApacInlandPremium71(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandPremium71 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacInlandPremium71 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandPremium71 = "REVIEW"
        Case Else
            CheckApacInlandPremium71 = "OK"
    End Select
End Function

Private Function LoadApacInlandPremium2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandPremium2 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadApacInlandPremium2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandPremium2", Err.Number, Err.Description
    LoadApacInlandPremium2 = False
End Function

Public Function CheckApacInlandPremium41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandPremium41 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacInlandPremium41 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandPremium41 = "REVIEW"
        Case Else
            CheckApacInlandPremium41 = "OK"
    End Select
End Function

Public Function CheckApacInlandPremium412(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandPremium412 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacInlandPremium412 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandPremium412 = "REVIEW"
        Case Else
            CheckApacInlandPremium412 = "OK"
    End Select
End Function

Private Function LoadApacInlandPremium3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandPremium3 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadApacInlandPremium3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandPremium3", Err.Number, Err.Description
    LoadApacInlandPremium3 = False
End Function

