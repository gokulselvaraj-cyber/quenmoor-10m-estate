VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerCargoContainer"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ContainerNo As String
Private m_CargoRef As String
Private m_CurrencyCode As String
Private m_NetAmount As Currency
Private m_Remarks As String
Private m_InsuredName As String
Private m_CountryCode As String
Private m_CreatedTs As Date
Private m_BrokerRef As String
Private m_RatePct As Currency
Private m_GrossAmount As Currency
Private m_UpdatedTs As Date
Private m_CreatedBy As String

Public Property Get ContainerNo() As String
    ContainerNo = m_ContainerNo
End Property

Public Property Let ContainerNo(ByVal vNewValue As String)
    m_ContainerNo = vNewValue
End Property

Public Property Get CargoRef() As String
    CargoRef = m_CargoRef
End Property

Public Property Let CargoRef(ByVal vNewValue As String)
    m_CargoRef = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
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

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Function CheckAmerCargoContainer11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerCargoContainer11 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerCargoContainer11 = "REFER"
        Case cAmount > cLimit
            CheckAmerCargoContainer11 = "REVIEW"
        Case Else
            CheckAmerCargoContainer11 = "OK"
    End Select
End Function

Private Function LoadAmerCargoContainer(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoContainer = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerCargoContainer = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoContainer", Err.Number, Err.Description
    LoadAmerCargoContainer = False
End Function

Private Function LoadAmerCargoContainer2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoContainer2 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerCargoContainer2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoContainer2", Err.Number, Err.Description
    LoadAmerCargoContainer2 = False
End Function

Private Function LoadAmerCargoContainer3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoContainer3 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerCargoContainer3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoContainer3", Err.Number, Err.Description
    LoadAmerCargoContainer3 = False
End Function

