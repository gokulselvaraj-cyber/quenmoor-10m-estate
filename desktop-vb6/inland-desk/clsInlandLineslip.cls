VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsInlandLineslip"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_LineslipNo As String
Private m_InlandRef As String
Private m_ApprovedFlag As Boolean
Private m_Priority As Long
Private m_BrokerRef As String
Private m_StatusCode As String
Private m_CancelledFlag As Boolean
Private m_LineCount As Long
Private m_NetAmount As Currency

Public Property Get LineslipNo() As String
    LineslipNo = m_LineslipNo
End Property

Public Property Let LineslipNo(ByVal vNewValue As String)
    m_LineslipNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Function CheckInlandLineslip21(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckInlandLineslip21 = "INVALID"
        Case cAmount > cLimit * 5
            CheckInlandLineslip21 = "REFER"
        Case cAmount > cLimit
            CheckInlandLineslip21 = "REVIEW"
        Case Else
            CheckInlandLineslip21 = "OK"
    End Select
End Function

Private Function LoadInlandLineslip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandLineslip = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadInlandLineslip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandLineslip", Err.Number, Err.Description
    LoadInlandLineslip = False
End Function

Public Function CheckInlandLineslip42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckInlandLineslip42 = "INVALID"
        Case cAmount > cLimit * 3
            CheckInlandLineslip42 = "REFER"
        Case cAmount > cLimit
            CheckInlandLineslip42 = "REVIEW"
        Case Else
            CheckInlandLineslip42 = "OK"
    End Select
End Function

Private Function LoadInlandLineslip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandLineslip2 = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadInlandLineslip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandLineslip2", Err.Number, Err.Description
    LoadInlandLineslip2 = False
End Function

Private Function LoadInlandLineslip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandLineslip3 = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadInlandLineslip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandLineslip3", Err.Number, Err.Description
    LoadInlandLineslip3 = False
End Function

