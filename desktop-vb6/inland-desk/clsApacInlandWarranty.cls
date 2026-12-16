VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacInlandWarranty"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_WarrantyNo As String
Private m_InlandRef As String
Private m_TaxAmount As Currency
Private m_VoyageRef As String
Private m_BrokerRef As String
Private m_RatePct As Currency
Private m_CountryCode As String
Private m_CancelledFlag As Boolean
Private m_GrossWeightKg As Currency
Private m_PortOfDischarge As String
Private m_CreatedTs As Date

Public Property Get WarrantyNo() As String
    WarrantyNo = m_WarrantyNo
End Property

Public Property Let WarrantyNo(ByVal vNewValue As String)
    m_WarrantyNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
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

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Private Function LoadApacInlandWarranty(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandWarranty = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadApacInlandWarranty = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandWarranty", Err.Number, Err.Description
    LoadApacInlandWarranty = False
End Function

