VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaProjectClause"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ClauseNo As String
Private m_ProjectRef As String
Private m_PortOfDischarge As String
Private m_Priority As Long
Private m_TreatyRef As String
Private m_PortOfLoading As String
Private m_VesselName As String
Private m_EffectiveDate As Date
Private m_BrokerRef As String
Private m_SurveyorRef As String
Private m_ContactEmail As String
Private m_DeductibleAmount As Currency
Private m_ApprovedFlag As Boolean

Public Property Get ClauseNo() As String
    ClauseNo = m_ClauseNo
End Property

Public Property Let ClauseNo(ByVal vNewValue As String)
    m_ClauseNo = vNewValue
End Property

Public Property Get ProjectRef() As String
    ProjectRef = m_ProjectRef
End Property

Public Property Let ProjectRef(ByVal vNewValue As String)
    m_ProjectRef = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Function CheckEmeaProjectClause77(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectClause77 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaProjectClause77 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectClause77 = "REVIEW"
        Case Else
            CheckEmeaProjectClause77 = "OK"
    End Select
End Function

Private Function LoadEmeaProjectClause(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectClause = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaProjectClause = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectClause", Err.Number, Err.Description
    LoadEmeaProjectClause = False
End Function

Private Function LoadEmeaProjectClause2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectClause2 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaProjectClause2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectClause2", Err.Number, Err.Description
    LoadEmeaProjectClause2 = False
End Function

