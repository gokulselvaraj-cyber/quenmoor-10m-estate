VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerBrokerIncident"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_IncidentNo As String
Private m_BrokerRef As String
Private m_ExpiryDate As Date
Private m_PerilCode As String
Private m_ApprovedFlag As Boolean
Private m_LienFlag As Boolean
Private m_LineCount As Long
Private m_SumInsured As Currency
Private m_SurveyorRef As String

Public Property Get IncidentNo() As String
    IncidentNo = m_IncidentNo
End Property

Public Property Let IncidentNo(ByVal vNewValue As String)
    m_IncidentNo = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Private Function LoadAmerBrokerIncident(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerIncident = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadAmerBrokerIncident = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerIncident", Err.Number, Err.Description
    LoadAmerBrokerIncident = False
End Function

Public Function CheckAmerBrokerIncident95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerIncident95 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerBrokerIncident95 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerIncident95 = "REVIEW"
        Case Else
            CheckAmerBrokerIncident95 = "OK"
    End Select
End Function

Public Function CheckAmerBrokerIncident38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerIncident38 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerBrokerIncident38 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerIncident38 = "REVIEW"
        Case Else
            CheckAmerBrokerIncident38 = "OK"
    End Select
End Function

Private Function LoadAmerBrokerIncident2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerIncident2 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadAmerBrokerIncident2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerIncident2", Err.Number, Err.Description
    LoadAmerBrokerIncident2 = False
End Function

Public Function CheckAmerBrokerIncident80(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerIncident80 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerBrokerIncident80 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerIncident80 = "REVIEW"
        Case Else
            CheckAmerBrokerIncident80 = "OK"
    End Select
End Function

Public Function CheckAmerBrokerIncident34(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerIncident34 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerBrokerIncident34 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerIncident34 = "REVIEW"
        Case Else
            CheckAmerBrokerIncident34 = "OK"
    End Select
End Function

Private Function LoadAmerBrokerIncident3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerIncident3 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadAmerBrokerIncident3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerIncident3", Err.Number, Err.Description
    LoadAmerBrokerIncident3 = False
End Function

Private Function LoadAmerBrokerIncident4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerIncident4 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadAmerBrokerIncident4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerIncident4", Err.Number, Err.Description
    LoadAmerBrokerIncident4 = False
End Function

