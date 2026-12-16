VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerHullIncident"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_IncidentNo As String
Private m_HullRef As String
Private m_StatusCode As String
Private m_PortOfDischarge As String
Private m_LineCount As Long
Private m_ApprovedFlag As Boolean
Private m_DeductibleAmount As Currency
Private m_ExpiryDate As Date
Private m_BrokerRef As String
Private m_TreatyRef As String
Private m_CountryCode As String
Private m_PortOfLoading As String

Public Property Get IncidentNo() As String
    IncidentNo = m_IncidentNo
End Property

Public Property Let IncidentNo(ByVal vNewValue As String)
    m_IncidentNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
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

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Function CheckAmerHullIncident4(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullIncident4 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerHullIncident4 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullIncident4 = "REVIEW"
        Case Else
            CheckAmerHullIncident4 = "OK"
    End Select
End Function

Private Function LoadAmerHullIncident(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_HULL_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerHullIncident = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadAmerHullIncident = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerHullIncident", Err.Number, Err.Description
    LoadAmerHullIncident = False
End Function

Private Function LoadAmerHullIncident2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_HULL_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerHullIncident2 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadAmerHullIncident2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerHullIncident2", Err.Number, Err.Description
    LoadAmerHullIncident2 = False
End Function

Public Function CheckAmerHullIncident12(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullIncident12 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerHullIncident12 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullIncident12 = "REVIEW"
        Case Else
            CheckAmerHullIncident12 = "OK"
    End Select
End Function

Public Function CheckAmerHullIncident44(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullIncident44 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerHullIncident44 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullIncident44 = "REVIEW"
        Case Else
            CheckAmerHullIncident44 = "OK"
    End Select
End Function

Private Function LoadAmerHullIncident3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_HULL_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerHullIncident3 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadAmerHullIncident3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerHullIncident3", Err.Number, Err.Description
    LoadAmerHullIncident3 = False
End Function

