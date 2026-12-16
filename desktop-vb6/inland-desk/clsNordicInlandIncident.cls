VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicInlandIncident"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_IncidentNo As String
Private m_InlandRef As String
Private m_SurveyorRef As String
Private m_CreatedBy As String
Private m_CountryCode As String
Private m_ApprovedFlag As Boolean
Private m_LineCount As Long
Private m_PortOfDischarge As String
Private m_LienFlag As Boolean
Private m_UpdatedTs As Date
Private m_ContainerCount As Long
Private m_VesselName As String

Public Property Get IncidentNo() As String
    IncidentNo = m_IncidentNo
End Property

Public Property Let IncidentNo(ByVal vNewValue As String)
    m_IncidentNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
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

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Function CheckNordicInlandIncident14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandIncident14 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandIncident14 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandIncident14 = "REVIEW"
        Case Else
            CheckNordicInlandIncident14 = "OK"
    End Select
End Function

Public Function CheckNordicInlandIncident11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandIncident11 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandIncident11 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandIncident11 = "REVIEW"
        Case Else
            CheckNordicInlandIncident11 = "OK"
    End Select
End Function

Public Function CheckNordicInlandIncident97(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandIncident97 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandIncident97 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandIncident97 = "REVIEW"
        Case Else
            CheckNordicInlandIncident97 = "OK"
    End Select
End Function

Public Function CheckNordicInlandIncident83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandIncident83 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandIncident83 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandIncident83 = "REVIEW"
        Case Else
            CheckNordicInlandIncident83 = "OK"
    End Select
End Function

Public Function CheckNordicInlandIncident53(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandIncident53 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandIncident53 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandIncident53 = "REVIEW"
        Case Else
            CheckNordicInlandIncident53 = "OK"
    End Select
End Function

Private Function LoadNordicInlandIncident(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandIncident = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadNordicInlandIncident = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandIncident", Err.Number, Err.Description
    LoadNordicInlandIncident = False
End Function

