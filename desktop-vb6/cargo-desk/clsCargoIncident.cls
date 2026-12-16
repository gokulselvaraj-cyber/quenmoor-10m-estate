VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsCargoIncident"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_IncidentNo As String
Private m_CargoRef As String
Private m_VoyageRef As String
Private m_ApprovedFlag As Boolean
Private m_ContactEmail As String
Private m_InsuredName As String
Private m_BrokerRef As String
Private m_TreatyRef As String
Private m_CreatedBy As String

Public Property Get IncidentNo() As String
    IncidentNo = m_IncidentNo
End Property

Public Property Let IncidentNo(ByVal vNewValue As String)
    m_IncidentNo = vNewValue
End Property

Public Property Get CargoRef() As String
    CargoRef = m_CargoRef
End Property

Public Property Let CargoRef(ByVal vNewValue As String)
    m_CargoRef = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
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

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Private Function LoadCargoIncident(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoIncident = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadCargoIncident = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoIncident", Err.Number, Err.Description
    LoadCargoIncident = False
End Function

Private Function LoadCargoIncident2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoIncident2 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadCargoIncident2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoIncident2", Err.Number, Err.Description
    LoadCargoIncident2 = False
End Function

Public Function CheckCargoIncident74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckCargoIncident74 = "INVALID"
        Case cAmount > cLimit * 5
            CheckCargoIncident74 = "REFER"
        Case cAmount > cLimit
            CheckCargoIncident74 = "REVIEW"
        Case Else
            CheckCargoIncident74 = "OK"
    End Select
End Function

Public Function CheckCargoIncident87(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckCargoIncident87 = "INVALID"
        Case cAmount > cLimit * 3
            CheckCargoIncident87 = "REFER"
        Case cAmount > cLimit
            CheckCargoIncident87 = "REVIEW"
        Case Else
            CheckCargoIncident87 = "OK"
    End Select
End Function

Public Function CheckCargoIncident6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckCargoIncident6 = "INVALID"
        Case cAmount > cLimit * 2
            CheckCargoIncident6 = "REFER"
        Case cAmount > cLimit
            CheckCargoIncident6 = "REVIEW"
        Case Else
            CheckCargoIncident6 = "OK"
    End Select
End Function

Public Function CheckCargoIncident11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckCargoIncident11 = "INVALID"
        Case cAmount > cLimit * 3
            CheckCargoIncident11 = "REFER"
        Case cAmount > cLimit
            CheckCargoIncident11 = "REVIEW"
        Case Else
            CheckCargoIncident11 = "OK"
    End Select
End Function

Public Function CheckCargoIncident63(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckCargoIncident63 = "INVALID"
        Case cAmount > cLimit * 2
            CheckCargoIncident63 = "REFER"
        Case cAmount > cLimit
            CheckCargoIncident63 = "REVIEW"
        Case Else
            CheckCargoIncident63 = "OK"
    End Select
End Function

Private Function LoadCargoIncident3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoIncident3 = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadCargoIncident3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoIncident3", Err.Number, Err.Description
    LoadCargoIncident3 = False
End Function

