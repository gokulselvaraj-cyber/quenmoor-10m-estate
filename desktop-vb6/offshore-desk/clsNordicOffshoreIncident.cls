VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicOffshoreIncident"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_IncidentNo As String
Private m_OffshoreRef As String
Private m_TreatyRef As String
Private m_GrossWeightKg As Currency
Private m_ReserveAmount As Currency
Private m_ContactEmail As String
Private m_VoyageRef As String
Private m_CountryCode As String
Private m_CargoClass As String
Private m_TaxAmount As Currency
Private m_CurrencyCode As String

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

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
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

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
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

Private Function LoadNordicOffshoreIncident(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreIncident = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadNordicOffshoreIncident = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreIncident", Err.Number, Err.Description
    LoadNordicOffshoreIncident = False
End Function

Private Function LoadNordicOffshoreIncident2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreIncident2 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadNordicOffshoreIncident2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreIncident2", Err.Number, Err.Description
    LoadNordicOffshoreIncident2 = False
End Function

