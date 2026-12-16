VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsBrokerDeductible"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DeductibleNo As String
Private m_BrokerRef As String
Private m_SettlementDate As Date
Private m_CancelledFlag As Boolean
Private m_CurrencyCode As String
Private m_TreatyRef As String
Private m_LineCount As Long
Private m_ContactEmail As String
Private m_TaxAmount As Currency

Public Property Get DeductibleNo() As String
    DeductibleNo = m_DeductibleNo
End Property

Public Property Let DeductibleNo(ByVal vNewValue As String)
    m_DeductibleNo = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Private Function LoadBrokerDeductible(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerDeductible = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadBrokerDeductible = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerDeductible", Err.Number, Err.Description
    LoadBrokerDeductible = False
End Function

Public Function CheckBrokerDeductible90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckBrokerDeductible90 = "INVALID"
        Case cAmount > cLimit * 5
            CheckBrokerDeductible90 = "REFER"
        Case cAmount > cLimit
            CheckBrokerDeductible90 = "REVIEW"
        Case Else
            CheckBrokerDeductible90 = "OK"
    End Select
End Function

Private Function LoadBrokerDeductible2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerDeductible2 = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadBrokerDeductible2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerDeductible2", Err.Number, Err.Description
    LoadBrokerDeductible2 = False
End Function

Public Function CheckBrokerDeductible5(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckBrokerDeductible5 = "INVALID"
        Case cAmount > cLimit * 5
            CheckBrokerDeductible5 = "REFER"
        Case cAmount > cLimit
            CheckBrokerDeductible5 = "REVIEW"
        Case Else
            CheckBrokerDeductible5 = "OK"
    End Select
End Function

Private Function LoadBrokerDeductible3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerDeductible3 = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadBrokerDeductible3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerDeductible3", Err.Number, Err.Description
    LoadBrokerDeductible3 = False
End Function

Public Function CheckBrokerDeductible46(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckBrokerDeductible46 = "INVALID"
        Case cAmount > cLimit * 2
            CheckBrokerDeductible46 = "REFER"
        Case cAmount > cLimit
            CheckBrokerDeductible46 = "REVIEW"
        Case Else
            CheckBrokerDeductible46 = "OK"
    End Select
End Function

Public Function CheckBrokerDeductible91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckBrokerDeductible91 = "INVALID"
        Case cAmount > cLimit * 2
            CheckBrokerDeductible91 = "REFER"
        Case cAmount > cLimit
            CheckBrokerDeductible91 = "REVIEW"
        Case Else
            CheckBrokerDeductible91 = "OK"
    End Select
End Function

Private Function LoadBrokerDeductible4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerDeductible4 = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadBrokerDeductible4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerDeductible4", Err.Number, Err.Description
    LoadBrokerDeductible4 = False
End Function

