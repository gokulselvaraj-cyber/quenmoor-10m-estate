VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaOffshoreCurrency"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_CurrencyNo As String
Private m_OffshoreRef As String
Private m_VoyageRef As String
Private m_Priority As Long
Private m_SettlementDate As Date
Private m_ReserveAmount As Currency
Private m_LienFlag As Boolean
Private m_CancelledFlag As Boolean
Private m_BrokerRef As String

Public Property Get CurrencyNo() As String
    CurrencyNo = m_CurrencyNo
End Property

Public Property Let CurrencyNo(ByVal vNewValue As String)
    m_CurrencyNo = vNewValue
End Property

Public Property Get OffshoreRef() As String
    OffshoreRef = m_OffshoreRef
End Property

Public Property Let OffshoreRef(ByVal vNewValue As String)
    m_OffshoreRef = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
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

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Function CheckIberiaOffshoreCurrency13(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreCurrency13 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaOffshoreCurrency13 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreCurrency13 = "REVIEW"
        Case Else
            CheckIberiaOffshoreCurrency13 = "OK"
    End Select
End Function

Private Function LoadIberiaOffshoreCurrency(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_OFFSHORE_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaOffshoreCurrency = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadIberiaOffshoreCurrency = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaOffshoreCurrency", Err.Number, Err.Description
    LoadIberiaOffshoreCurrency = False
End Function

Public Function CheckIberiaOffshoreCurrency29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreCurrency29 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaOffshoreCurrency29 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreCurrency29 = "REVIEW"
        Case Else
            CheckIberiaOffshoreCurrency29 = "OK"
    End Select
End Function

Public Function CheckIberiaOffshoreCurrency50(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreCurrency50 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaOffshoreCurrency50 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreCurrency50 = "REVIEW"
        Case Else
            CheckIberiaOffshoreCurrency50 = "OK"
    End Select
End Function

Private Function LoadIberiaOffshoreCurrency2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_OFFSHORE_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaOffshoreCurrency2 = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadIberiaOffshoreCurrency2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaOffshoreCurrency2", Err.Number, Err.Description
    LoadIberiaOffshoreCurrency2 = False
End Function

Private Function LoadIberiaOffshoreCurrency3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_OFFSHORE_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaOffshoreCurrency3 = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadIberiaOffshoreCurrency3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaOffshoreCurrency3", Err.Number, Err.Description
    LoadIberiaOffshoreCurrency3 = False
End Function

Private Function LoadIberiaOffshoreCurrency4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_OFFSHORE_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaOffshoreCurrency4 = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadIberiaOffshoreCurrency4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaOffshoreCurrency4", Err.Number, Err.Description
    LoadIberiaOffshoreCurrency4 = False
End Function

