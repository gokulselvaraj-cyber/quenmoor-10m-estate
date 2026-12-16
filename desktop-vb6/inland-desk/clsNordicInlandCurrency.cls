VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicInlandCurrency"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_CurrencyNo As String
Private m_InlandRef As String
Private m_UpdatedTs As Date
Private m_CancelledFlag As Boolean
Private m_SettlementDate As Date
Private m_CreatedTs As Date
Private m_CurrencyCode As String
Private m_CountryCode As String
Private m_ExpiryDate As Date

Public Property Get CurrencyNo() As String
    CurrencyNo = m_CurrencyNo
End Property

Public Property Let CurrencyNo(ByVal vNewValue As String)
    m_CurrencyNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Private Function LoadNordicInlandCurrency(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandCurrency = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadNordicInlandCurrency = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandCurrency", Err.Number, Err.Description
    LoadNordicInlandCurrency = False
End Function

Public Function CheckNordicInlandCurrency72(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandCurrency72 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandCurrency72 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandCurrency72 = "REVIEW"
        Case Else
            CheckNordicInlandCurrency72 = "OK"
    End Select
End Function

Private Function LoadNordicInlandCurrency2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandCurrency2 = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadNordicInlandCurrency2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandCurrency2", Err.Number, Err.Description
    LoadNordicInlandCurrency2 = False
End Function

Private Function LoadNordicInlandCurrency3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandCurrency3 = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadNordicInlandCurrency3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandCurrency3", Err.Number, Err.Description
    LoadNordicInlandCurrency3 = False
End Function

Private Function LoadNordicInlandCurrency4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandCurrency4 = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadNordicInlandCurrency4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandCurrency4", Err.Number, Err.Description
    LoadNordicInlandCurrency4 = False
End Function

Public Function CheckNordicInlandCurrency14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandCurrency14 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandCurrency14 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandCurrency14 = "REVIEW"
        Case Else
            CheckNordicInlandCurrency14 = "OK"
    End Select
End Function

Public Function CheckNordicInlandCurrency36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandCurrency36 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicInlandCurrency36 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandCurrency36 = "REVIEW"
        Case Else
            CheckNordicInlandCurrency36 = "OK"
    End Select
End Function

Public Function CheckNordicInlandCurrency86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandCurrency86 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicInlandCurrency86 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandCurrency86 = "REVIEW"
        Case Else
            CheckNordicInlandCurrency86 = "OK"
    End Select
End Function

