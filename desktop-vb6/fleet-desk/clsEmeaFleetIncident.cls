VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaFleetIncident"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_IncidentNo As String
Private m_FleetRef As String
Private m_PortOfLoading As String
Private m_DeductibleAmount As Currency
Private m_Quantity As Long
Private m_PortOfDischarge As String
Private m_InsuredName As String
Private m_EffectiveDate As Date
Private m_CancelledFlag As Boolean
Private m_NetAmount As Currency

Public Property Get IncidentNo() As String
    IncidentNo = m_IncidentNo
End Property

Public Property Let IncidentNo(ByVal vNewValue As String)
    m_IncidentNo = vNewValue
End Property

Public Property Get FleetRef() As String
    FleetRef = m_FleetRef
End Property

Public Property Let FleetRef(ByVal vNewValue As String)
    m_FleetRef = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Function CheckEmeaFleetIncident62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetIncident62 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaFleetIncident62 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetIncident62 = "REVIEW"
        Case Else
            CheckEmeaFleetIncident62 = "OK"
    End Select
End Function

Private Function LoadEmeaFleetIncident(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetIncident = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaFleetIncident = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetIncident", Err.Number, Err.Description
    LoadEmeaFleetIncident = False
End Function

Public Function CheckEmeaFleetIncident41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetIncident41 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetIncident41 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetIncident41 = "REVIEW"
        Case Else
            CheckEmeaFleetIncident41 = "OK"
    End Select
End Function

Private Function LoadEmeaFleetIncident2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetIncident2 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaFleetIncident2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetIncident2", Err.Number, Err.Description
    LoadEmeaFleetIncident2 = False
End Function

Private Function LoadEmeaFleetIncident3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetIncident3 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaFleetIncident3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetIncident3", Err.Number, Err.Description
    LoadEmeaFleetIncident3 = False
End Function

