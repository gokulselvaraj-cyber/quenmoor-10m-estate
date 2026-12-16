VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaMarineIncident"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_IncidentNo As String
Private m_MarineRef As String
Private m_PerilCode As String
Private m_SurveyorRef As String
Private m_InsuredName As String
Private m_LineCount As Long
Private m_CreatedTs As Date
Private m_ApprovedFlag As Boolean
Private m_PortOfLoading As String
Private m_StatusCode As String
Private m_ContactEmail As String

Public Property Get IncidentNo() As String
    IncidentNo = m_IncidentNo
End Property

Public Property Let IncidentNo(ByVal vNewValue As String)
    m_IncidentNo = vNewValue
End Property

Public Property Get MarineRef() As String
    MarineRef = m_MarineRef
End Property

Public Property Let MarineRef(ByVal vNewValue As String)
    m_MarineRef = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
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

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Private Function LoadIberiaMarineIncident(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineIncident = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadIberiaMarineIncident = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineIncident", Err.Number, Err.Description
    LoadIberiaMarineIncident = False
End Function

Public Function CheckIberiaMarineIncident53(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineIncident53 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaMarineIncident53 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineIncident53 = "REVIEW"
        Case Else
            CheckIberiaMarineIncident53 = "OK"
    End Select
End Function

Public Function CheckIberiaMarineIncident52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineIncident52 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaMarineIncident52 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineIncident52 = "REVIEW"
        Case Else
            CheckIberiaMarineIncident52 = "OK"
    End Select
End Function

