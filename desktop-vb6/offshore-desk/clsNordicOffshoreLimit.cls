VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicOffshoreLimit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_LimitNo As String
Private m_OffshoreRef As String
Private m_CancelledFlag As Boolean
Private m_TreatyRef As String
Private m_BrokerRef As String
Private m_VesselName As String
Private m_CreatedBy As String
Private m_LineCount As Long
Private m_GrossAmount As Currency
Private m_InsuredName As String
Private m_PerilCode As String
Private m_PortOfDischarge As String

Public Property Get LimitNo() As String
    LimitNo = m_LimitNo
End Property

Public Property Let LimitNo(ByVal vNewValue As String)
    m_LimitNo = vNewValue
End Property

Public Property Get OffshoreRef() As String
    OffshoreRef = m_OffshoreRef
End Property

Public Property Let OffshoreRef(ByVal vNewValue As String)
    m_OffshoreRef = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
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

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Function CheckNordicOffshoreLimit13(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicOffshoreLimit13 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicOffshoreLimit13 = "REFER"
        Case cAmount > cLimit
            CheckNordicOffshoreLimit13 = "REVIEW"
        Case Else
            CheckNordicOffshoreLimit13 = "OK"
    End Select
End Function

Private Function LoadNordicOffshoreLimit(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_LIMIT WHERE LIMIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreLimit = False
    Else
        m_LimitNo = rs.Fields("LIMIT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadNordicOffshoreLimit = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreLimit", Err.Number, Err.Description
    LoadNordicOffshoreLimit = False
End Function

Public Function CheckNordicOffshoreLimit14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicOffshoreLimit14 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicOffshoreLimit14 = "REFER"
        Case cAmount > cLimit
            CheckNordicOffshoreLimit14 = "REVIEW"
        Case Else
            CheckNordicOffshoreLimit14 = "OK"
    End Select
End Function

Private Function LoadNordicOffshoreLimit2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_LIMIT WHERE LIMIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreLimit2 = False
    Else
        m_LimitNo = rs.Fields("LIMIT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadNordicOffshoreLimit2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreLimit2", Err.Number, Err.Description
    LoadNordicOffshoreLimit2 = False
End Function

Private Function LoadNordicOffshoreLimit3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_LIMIT WHERE LIMIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreLimit3 = False
    Else
        m_LimitNo = rs.Fields("LIMIT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadNordicOffshoreLimit3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreLimit3", Err.Number, Err.Description
    LoadNordicOffshoreLimit3 = False
End Function

Public Function CheckNordicOffshoreLimit41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicOffshoreLimit41 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicOffshoreLimit41 = "REFER"
        Case cAmount > cLimit
            CheckNordicOffshoreLimit41 = "REVIEW"
        Case Else
            CheckNordicOffshoreLimit41 = "OK"
    End Select
End Function

Public Function CheckNordicOffshoreLimit62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicOffshoreLimit62 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicOffshoreLimit62 = "REFER"
        Case cAmount > cLimit
            CheckNordicOffshoreLimit62 = "REVIEW"
        Case Else
            CheckNordicOffshoreLimit62 = "OK"
    End Select
End Function

