VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicLiabilityIncident"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_IncidentNo As String
Private m_LiabilityRef As String
Private m_TreatyRef As String
Private m_SettlementDate As Date
Private m_ReserveAmount As Currency
Private m_LienFlag As Boolean
Private m_CurrencyCode As String
Private m_CargoClass As String
Private m_PortOfDischarge As String
Private m_CancelledFlag As Boolean
Private m_EffectiveDate As Date
Private m_GrossAmount As Currency
Private m_VesselName As String

Public Property Get IncidentNo() As String
    IncidentNo = m_IncidentNo
End Property

Public Property Let IncidentNo(ByVal vNewValue As String)
    m_IncidentNo = vNewValue
End Property

Public Property Get LiabilityRef() As String
    LiabilityRef = m_LiabilityRef
End Property

Public Property Let LiabilityRef(ByVal vNewValue As String)
    m_LiabilityRef = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Private Function LoadNordicLiabilityIncident(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityIncident = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadNordicLiabilityIncident = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityIncident", Err.Number, Err.Description
    LoadNordicLiabilityIncident = False
End Function

Public Function CheckNordicLiabilityIncident58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicLiabilityIncident58 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicLiabilityIncident58 = "REFER"
        Case cAmount > cLimit
            CheckNordicLiabilityIncident58 = "REVIEW"
        Case Else
            CheckNordicLiabilityIncident58 = "OK"
    End Select
End Function

Private Function LoadNordicLiabilityIncident2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityIncident2 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadNordicLiabilityIncident2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityIncident2", Err.Number, Err.Description
    LoadNordicLiabilityIncident2 = False
End Function

Private Function LoadNordicLiabilityIncident3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityIncident3 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadNordicLiabilityIncident3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityIncident3", Err.Number, Err.Description
    LoadNordicLiabilityIncident3 = False
End Function

Private Function LoadNordicLiabilityIncident4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityIncident4 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadNordicLiabilityIncident4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityIncident4", Err.Number, Err.Description
    LoadNordicLiabilityIncident4 = False
End Function

Public Function CheckNordicLiabilityIncident14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicLiabilityIncident14 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicLiabilityIncident14 = "REFER"
        Case cAmount > cLimit
            CheckNordicLiabilityIncident14 = "REVIEW"
        Case Else
            CheckNordicLiabilityIncident14 = "OK"
    End Select
End Function

