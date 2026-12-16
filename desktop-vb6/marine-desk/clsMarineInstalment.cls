VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsMarineInstalment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_InstalmentNo As String
Private m_MarineRef As String
Private m_CancelledFlag As Boolean
Private m_SurveyorRef As String
Private m_ExpiryDate As Date
Private m_BrokerRef As String
Private m_CreatedTs As Date
Private m_Priority As Long
Private m_DeductibleAmount As Currency
Private m_ContactEmail As String
Private m_TreatyRef As String

Public Property Get InstalmentNo() As String
    InstalmentNo = m_InstalmentNo
End Property

Public Property Let InstalmentNo(ByVal vNewValue As String)
    m_InstalmentNo = vNewValue
End Property

Public Property Get MarineRef() As String
    MarineRef = m_MarineRef
End Property

Public Property Let MarineRef(ByVal vNewValue As String)
    m_MarineRef = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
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

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Private Function LoadMarineInstalment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_INSTALMENT WHERE INSTALMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineInstalment = False
    Else
        m_InstalmentNo = rs.Fields("INSTALMENT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadMarineInstalment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineInstalment", Err.Number, Err.Description
    LoadMarineInstalment = False
End Function

Private Function LoadMarineInstalment2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_INSTALMENT WHERE INSTALMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineInstalment2 = False
    Else
        m_InstalmentNo = rs.Fields("INSTALMENT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadMarineInstalment2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineInstalment2", Err.Number, Err.Description
    LoadMarineInstalment2 = False
End Function

Public Function CheckMarineInstalment62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckMarineInstalment62 = "INVALID"
        Case cAmount > cLimit * 2
            CheckMarineInstalment62 = "REFER"
        Case cAmount > cLimit
            CheckMarineInstalment62 = "REVIEW"
        Case Else
            CheckMarineInstalment62 = "OK"
    End Select
End Function

Private Function LoadMarineInstalment3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_INSTALMENT WHERE INSTALMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineInstalment3 = False
    Else
        m_InstalmentNo = rs.Fields("INSTALMENT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadMarineInstalment3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineInstalment3", Err.Number, Err.Description
    LoadMarineInstalment3 = False
End Function

