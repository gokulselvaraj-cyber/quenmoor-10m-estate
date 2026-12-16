VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaBrokerAudit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_AuditNo As String
Private m_BrokerRef As String
Private m_LienFlag As Boolean
Private m_ContainerCount As Long
Private m_StatusCode As String
Private m_SumInsured As Currency
Private m_ExpiryDate As Date
Private m_GrossAmount As Currency
Private m_EffectiveDate As Date
Private m_Priority As Long
Private m_CreatedTs As Date
Private m_PortOfDischarge As String
Private m_LineCount As Long

Public Property Get AuditNo() As String
    AuditNo = m_AuditNo
End Property

Public Property Let AuditNo(ByVal vNewValue As String)
    m_AuditNo = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Private Function LoadEmeaBrokerAudit(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_BROKER_AUDIT WHERE AUDIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaBrokerAudit = False
    Else
        m_AuditNo = rs.Fields("AUDIT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadEmeaBrokerAudit = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaBrokerAudit", Err.Number, Err.Description
    LoadEmeaBrokerAudit = False
End Function

Public Function CheckEmeaBrokerAudit37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerAudit37 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaBrokerAudit37 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerAudit37 = "REVIEW"
        Case Else
            CheckEmeaBrokerAudit37 = "OK"
    End Select
End Function

Public Function CheckEmeaBrokerAudit14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerAudit14 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaBrokerAudit14 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerAudit14 = "REVIEW"
        Case Else
            CheckEmeaBrokerAudit14 = "OK"
    End Select
End Function

Private Function LoadEmeaBrokerAudit2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_BROKER_AUDIT WHERE AUDIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaBrokerAudit2 = False
    Else
        m_AuditNo = rs.Fields("AUDIT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadEmeaBrokerAudit2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaBrokerAudit2", Err.Number, Err.Description
    LoadEmeaBrokerAudit2 = False
End Function

