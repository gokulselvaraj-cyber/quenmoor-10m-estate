VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacHullPort"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PortNo As String
Private m_HullRef As String
Private m_GrossWeightKg As Currency
Private m_BrokerRef As String
Private m_PerilCode As String
Private m_DeductibleAmount As Currency
Private m_LineCount As Long
Private m_TaxAmount As Currency
Private m_UpdatedTs As Date
Private m_VesselName As String
Private m_ContactEmail As String
Private m_Quantity As Long
Private m_PortOfLoading As String

Public Property Get PortNo() As String
    PortNo = m_PortNo
End Property

Public Property Let PortNo(ByVal vNewValue As String)
    m_PortNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Private Function LoadApacHullPort(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullPort = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadApacHullPort = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullPort", Err.Number, Err.Description
    LoadApacHullPort = False
End Function

Private Function LoadApacHullPort2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullPort2 = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadApacHullPort2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullPort2", Err.Number, Err.Description
    LoadApacHullPort2 = False
End Function

Public Function CheckApacHullPort73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacHullPort73 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacHullPort73 = "REFER"
        Case cAmount > cLimit
            CheckApacHullPort73 = "REVIEW"
        Case Else
            CheckApacHullPort73 = "OK"
    End Select
End Function

Private Function LoadApacHullPort3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullPort3 = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadApacHullPort3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullPort3", Err.Number, Err.Description
    LoadApacHullPort3 = False
End Function

