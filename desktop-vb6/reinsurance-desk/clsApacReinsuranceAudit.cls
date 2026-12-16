VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacReinsuranceAudit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_AuditNo As String
Private m_ReinsuranceRef As String
Private m_ExpiryDate As Date
Private m_VesselName As String
Private m_LineCount As Long
Private m_PortOfDischarge As String
Private m_ApprovedFlag As Boolean
Private m_SurveyorRef As String
Private m_ContainerCount As Long
Private m_LienFlag As Boolean
Private m_CargoClass As String

Public Property Get AuditNo() As String
    AuditNo = m_AuditNo
End Property

Public Property Let AuditNo(ByVal vNewValue As String)
    m_AuditNo = vNewValue
End Property

Public Property Get ReinsuranceRef() As String
    ReinsuranceRef = m_ReinsuranceRef
End Property

Public Property Let ReinsuranceRef(ByVal vNewValue As String)
    m_ReinsuranceRef = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Function CheckApacReinsuranceAudit57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceAudit57 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacReinsuranceAudit57 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceAudit57 = "REVIEW"
        Case Else
            CheckApacReinsuranceAudit57 = "OK"
    End Select
End Function

Public Function CheckApacReinsuranceAudit45(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceAudit45 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacReinsuranceAudit45 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceAudit45 = "REVIEW"
        Case Else
            CheckApacReinsuranceAudit45 = "OK"
    End Select
End Function

Public Function CheckApacReinsuranceAudit98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceAudit98 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacReinsuranceAudit98 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceAudit98 = "REVIEW"
        Case Else
            CheckApacReinsuranceAudit98 = "OK"
    End Select
End Function

Private Function LoadApacReinsuranceAudit(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_AUDIT WHERE AUDIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceAudit = False
    Else
        m_AuditNo = rs.Fields("AUDIT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadApacReinsuranceAudit = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceAudit", Err.Number, Err.Description
    LoadApacReinsuranceAudit = False
End Function

Public Function CheckApacReinsuranceAudit13(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceAudit13 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacReinsuranceAudit13 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceAudit13 = "REVIEW"
        Case Else
            CheckApacReinsuranceAudit13 = "OK"
    End Select
End Function

