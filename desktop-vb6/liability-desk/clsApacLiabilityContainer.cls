VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacLiabilityContainer"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ContainerNo As String
Private m_LiabilityRef As String
Private m_RatePct As Currency
Private m_Quantity As Long
Private m_LienFlag As Boolean
Private m_CountryCode As String
Private m_Priority As Long
Private m_CurrencyCode As String
Private m_DeductibleAmount As Currency
Private m_PortOfLoading As String
Private m_NetAmount As Currency
Private m_SettlementDate As Date

Public Property Get ContainerNo() As String
    ContainerNo = m_ContainerNo
End Property

Public Property Let ContainerNo(ByVal vNewValue As String)
    m_ContainerNo = vNewValue
End Property

Public Property Get LiabilityRef() As String
    LiabilityRef = m_LiabilityRef
End Property

Public Property Let LiabilityRef(ByVal vNewValue As String)
    m_LiabilityRef = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Function CheckApacLiabilityContainer1(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacLiabilityContainer1 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacLiabilityContainer1 = "REFER"
        Case cAmount > cLimit
            CheckApacLiabilityContainer1 = "REVIEW"
        Case Else
            CheckApacLiabilityContainer1 = "OK"
    End Select
End Function

Private Function LoadApacLiabilityContainer(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_LIABILITY_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacLiabilityContainer = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadApacLiabilityContainer = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacLiabilityContainer", Err.Number, Err.Description
    LoadApacLiabilityContainer = False
End Function

Public Function CheckApacLiabilityContainer81(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacLiabilityContainer81 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacLiabilityContainer81 = "REFER"
        Case cAmount > cLimit
            CheckApacLiabilityContainer81 = "REVIEW"
        Case Else
            CheckApacLiabilityContainer81 = "OK"
    End Select
End Function

Public Function CheckApacLiabilityContainer62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacLiabilityContainer62 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacLiabilityContainer62 = "REFER"
        Case cAmount > cLimit
            CheckApacLiabilityContainer62 = "REVIEW"
        Case Else
            CheckApacLiabilityContainer62 = "OK"
    End Select
End Function

Public Function CheckApacLiabilityContainer85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacLiabilityContainer85 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacLiabilityContainer85 = "REFER"
        Case cAmount > cLimit
            CheckApacLiabilityContainer85 = "REVIEW"
        Case Else
            CheckApacLiabilityContainer85 = "OK"
    End Select
End Function

Private Function LoadApacLiabilityContainer2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_LIABILITY_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacLiabilityContainer2 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadApacLiabilityContainer2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacLiabilityContainer2", Err.Number, Err.Description
    LoadApacLiabilityContainer2 = False
End Function

