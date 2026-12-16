VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicMarineClause"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ClauseNo As String
Private m_MarineRef As String
Private m_VesselName As String
Private m_CreatedBy As String
Private m_PerilCode As String
Private m_SumInsured As Currency
Private m_BrokerRef As String
Private m_TaxAmount As Currency
Private m_InsuredName As String
Private m_CurrencyCode As String
Private m_GrossWeightKg As Currency

Public Property Get ClauseNo() As String
    ClauseNo = m_ClauseNo
End Property

Public Property Let ClauseNo(ByVal vNewValue As String)
    m_ClauseNo = vNewValue
End Property

Public Property Get MarineRef() As String
    MarineRef = m_MarineRef
End Property

Public Property Let MarineRef(ByVal vNewValue As String)
    m_MarineRef = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Private Function LoadNordicMarineClause(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_MARINE_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicMarineClause = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicMarineClause = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicMarineClause", Err.Number, Err.Description
    LoadNordicMarineClause = False
End Function

Private Function LoadNordicMarineClause2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_MARINE_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicMarineClause2 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicMarineClause2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicMarineClause2", Err.Number, Err.Description
    LoadNordicMarineClause2 = False
End Function

Private Function LoadNordicMarineClause3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_MARINE_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicMarineClause3 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicMarineClause3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicMarineClause3", Err.Number, Err.Description
    LoadNordicMarineClause3 = False
End Function

Private Function LoadNordicMarineClause4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_MARINE_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicMarineClause4 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicMarineClause4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicMarineClause4", Err.Number, Err.Description
    LoadNordicMarineClause4 = False
End Function

Private Function LoadNordicMarineClause5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_MARINE_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicMarineClause5 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicMarineClause5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicMarineClause5", Err.Number, Err.Description
    LoadNordicMarineClause5 = False
End Function

Private Function LoadNordicMarineClause6(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_MARINE_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicMarineClause6 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicMarineClause6 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicMarineClause6", Err.Number, Err.Description
    LoadNordicMarineClause6 = False
End Function

