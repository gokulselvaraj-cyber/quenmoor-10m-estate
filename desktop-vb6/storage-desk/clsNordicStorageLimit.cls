VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicStorageLimit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_LimitNo As String
Private m_StorageRef As String
Private m_CreatedTs As Date
Private m_InsuredName As String
Private m_LineCount As Long
Private m_PerilCode As String
Private m_CountryCode As String
Private m_CurrencyCode As String
Private m_Remarks As String
Private m_BrokerRef As String
Private m_ContainerCount As Long
Private m_TreatyRef As String

Public Property Get LimitNo() As String
    LimitNo = m_LimitNo
End Property

Public Property Let LimitNo(ByVal vNewValue As String)
    m_LimitNo = vNewValue
End Property

Public Property Get StorageRef() As String
    StorageRef = m_StorageRef
End Property

Public Property Let StorageRef(ByVal vNewValue As String)
    m_StorageRef = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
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

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Function CheckNordicStorageLimit91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageLimit91 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicStorageLimit91 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageLimit91 = "REVIEW"
        Case Else
            CheckNordicStorageLimit91 = "OK"
    End Select
End Function

Public Function CheckNordicStorageLimit65(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageLimit65 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicStorageLimit65 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageLimit65 = "REVIEW"
        Case Else
            CheckNordicStorageLimit65 = "OK"
    End Select
End Function

Private Function LoadNordicStorageLimit(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_LIMIT WHERE LIMIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageLimit = False
    Else
        m_LimitNo = rs.Fields("LIMIT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadNordicStorageLimit = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageLimit", Err.Number, Err.Description
    LoadNordicStorageLimit = False
End Function

Private Function LoadNordicStorageLimit2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_LIMIT WHERE LIMIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageLimit2 = False
    Else
        m_LimitNo = rs.Fields("LIMIT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadNordicStorageLimit2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageLimit2", Err.Number, Err.Description
    LoadNordicStorageLimit2 = False
End Function

Private Function LoadNordicStorageLimit3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_LIMIT WHERE LIMIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageLimit3 = False
    Else
        m_LimitNo = rs.Fields("LIMIT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadNordicStorageLimit3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageLimit3", Err.Number, Err.Description
    LoadNordicStorageLimit3 = False
End Function

Private Function LoadNordicStorageLimit4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_LIMIT WHERE LIMIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageLimit4 = False
    Else
        m_LimitNo = rs.Fields("LIMIT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadNordicStorageLimit4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageLimit4", Err.Number, Err.Description
    LoadNordicStorageLimit4 = False
End Function

