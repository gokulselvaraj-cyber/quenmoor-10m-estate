VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerReinsuranceContainer"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ContainerNo As String
Private m_ReinsuranceRef As String
Private m_PortOfLoading As String
Private m_TaxAmount As Currency
Private m_CurrencyCode As String
Private m_PerilCode As String
Private m_CountryCode As String
Private m_EffectiveDate As Date
Private m_RatePct As Currency
Private m_ApprovedFlag As Boolean

Public Property Get ContainerNo() As String
    ContainerNo = m_ContainerNo
End Property

Public Property Let ContainerNo(ByVal vNewValue As String)
    m_ContainerNo = vNewValue
End Property

Public Property Get ReinsuranceRef() As String
    ReinsuranceRef = m_ReinsuranceRef
End Property

Public Property Let ReinsuranceRef(ByVal vNewValue As String)
    m_ReinsuranceRef = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Function CheckAmerReinsuranceContainer37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceContainer37 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerReinsuranceContainer37 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceContainer37 = "REVIEW"
        Case Else
            CheckAmerReinsuranceContainer37 = "OK"
    End Select
End Function

Public Function CheckAmerReinsuranceContainer2(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceContainer2 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerReinsuranceContainer2 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceContainer2 = "REVIEW"
        Case Else
            CheckAmerReinsuranceContainer2 = "OK"
    End Select
End Function

Public Function CheckAmerReinsuranceContainer97(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceContainer97 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerReinsuranceContainer97 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceContainer97 = "REVIEW"
        Case Else
            CheckAmerReinsuranceContainer97 = "OK"
    End Select
End Function

Public Function CheckAmerReinsuranceContainer5(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceContainer5 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerReinsuranceContainer5 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceContainer5 = "REVIEW"
        Case Else
            CheckAmerReinsuranceContainer5 = "OK"
    End Select
End Function

Private Function LoadAmerReinsuranceContainer(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_REINSURANCE_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerReinsuranceContainer = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerReinsuranceContainer = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerReinsuranceContainer", Err.Number, Err.Description
    LoadAmerReinsuranceContainer = False
End Function

