VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerMarineCurrency"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_CurrencyNo As String
Private m_MarineRef As String
Private m_GrossWeightKg As Currency
Private m_ReserveAmount As Currency
Private m_TreatyRef As String
Private m_CargoClass As String
Private m_VesselName As String
Private m_DeductibleAmount As Currency
Private m_CurrencyCode As String
Private m_ContactEmail As String
Private m_CountryCode As String
Private m_SumInsured As Currency
Private m_VoyageRef As String
Private m_ContainerCount As Long

Public Property Get CurrencyNo() As String
    CurrencyNo = m_CurrencyNo
End Property

Public Property Let CurrencyNo(ByVal vNewValue As String)
    m_CurrencyNo = vNewValue
End Property

Public Property Get MarineRef() As String
    MarineRef = m_MarineRef
End Property

Public Property Let MarineRef(ByVal vNewValue As String)
    m_MarineRef = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Private Function LoadAmerMarineCurrency(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineCurrency = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadAmerMarineCurrency = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineCurrency", Err.Number, Err.Description
    LoadAmerMarineCurrency = False
End Function

Public Function CheckAmerMarineCurrency29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineCurrency29 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerMarineCurrency29 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineCurrency29 = "REVIEW"
        Case Else
            CheckAmerMarineCurrency29 = "OK"
    End Select
End Function

Private Function LoadAmerMarineCurrency2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineCurrency2 = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadAmerMarineCurrency2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineCurrency2", Err.Number, Err.Description
    LoadAmerMarineCurrency2 = False
End Function

Public Function CheckAmerMarineCurrency73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineCurrency73 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerMarineCurrency73 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineCurrency73 = "REVIEW"
        Case Else
            CheckAmerMarineCurrency73 = "OK"
    End Select
End Function

Public Function CheckAmerMarineCurrency44(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineCurrency44 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerMarineCurrency44 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineCurrency44 = "REVIEW"
        Case Else
            CheckAmerMarineCurrency44 = "OK"
    End Select
End Function

Public Function CheckAmerMarineCurrency70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineCurrency70 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerMarineCurrency70 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineCurrency70 = "REVIEW"
        Case Else
            CheckAmerMarineCurrency70 = "OK"
    End Select
End Function

