VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacOffshoreAudit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_AuditNo As String
Private m_OffshoreRef As String
Private m_SettlementDate As Date
Private m_VesselName As String
Private m_VoyageRef As String
Private m_RatePct As Currency
Private m_SurveyorRef As String
Private m_CancelledFlag As Boolean
Private m_NetAmount As Currency

Public Property Get AuditNo() As String
    AuditNo = m_AuditNo
End Property

Public Property Let AuditNo(ByVal vNewValue As String)
    m_AuditNo = vNewValue
End Property

Public Property Get OffshoreRef() As String
    OffshoreRef = m_OffshoreRef
End Property

Public Property Let OffshoreRef(ByVal vNewValue As String)
    m_OffshoreRef = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Private Function LoadApacOffshoreAudit(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_AUDIT WHERE AUDIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreAudit = False
    Else
        m_AuditNo = rs.Fields("AUDIT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadApacOffshoreAudit = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreAudit", Err.Number, Err.Description
    LoadApacOffshoreAudit = False
End Function

Public Function CheckApacOffshoreAudit93(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreAudit93 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacOffshoreAudit93 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreAudit93 = "REVIEW"
        Case Else
            CheckApacOffshoreAudit93 = "OK"
    End Select
End Function

Public Function CheckApacOffshoreAudit51(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreAudit51 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacOffshoreAudit51 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreAudit51 = "REVIEW"
        Case Else
            CheckApacOffshoreAudit51 = "OK"
    End Select
End Function

Public Function CheckApacOffshoreAudit41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreAudit41 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacOffshoreAudit41 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreAudit41 = "REVIEW"
        Case Else
            CheckApacOffshoreAudit41 = "OK"
    End Select
End Function

Public Function CheckApacOffshoreAudit28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreAudit28 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacOffshoreAudit28 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreAudit28 = "REVIEW"
        Case Else
            CheckApacOffshoreAudit28 = "OK"
    End Select
End Function

Private Function LoadApacOffshoreAudit2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_AUDIT WHERE AUDIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreAudit2 = False
    Else
        m_AuditNo = rs.Fields("AUDIT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadApacOffshoreAudit2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreAudit2", Err.Number, Err.Description
    LoadApacOffshoreAudit2 = False
End Function

