VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaMarineDeductible"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DeductibleNo As String
Private m_MarineRef As String
Private m_PerilCode As String
Private m_SurveyorRef As String
Private m_NetAmount As Currency
Private m_VoyageRef As String
Private m_PortOfDischarge As String
Private m_EffectiveDate As Date
Private m_ContactEmail As String
Private m_LienFlag As Boolean
Private m_RatePct As Currency
Private m_VesselName As String

Public Property Get DeductibleNo() As String
    DeductibleNo = m_DeductibleNo
End Property

Public Property Let DeductibleNo(ByVal vNewValue As String)
    m_DeductibleNo = vNewValue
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

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Function CheckIberiaMarineDeductible55(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineDeductible55 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaMarineDeductible55 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineDeductible55 = "REVIEW"
        Case Else
            CheckIberiaMarineDeductible55 = "OK"
    End Select
End Function

Public Function CheckIberiaMarineDeductible45(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineDeductible45 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaMarineDeductible45 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineDeductible45 = "REVIEW"
        Case Else
            CheckIberiaMarineDeductible45 = "OK"
    End Select
End Function

Public Function CheckIberiaMarineDeductible60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineDeductible60 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaMarineDeductible60 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineDeductible60 = "REVIEW"
        Case Else
            CheckIberiaMarineDeductible60 = "OK"
    End Select
End Function

Public Function CheckIberiaMarineDeductible10(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineDeductible10 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaMarineDeductible10 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineDeductible10 = "REVIEW"
        Case Else
            CheckIberiaMarineDeductible10 = "OK"
    End Select
End Function

Public Function CheckIberiaMarineDeductible67(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineDeductible67 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaMarineDeductible67 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineDeductible67 = "REVIEW"
        Case Else
            CheckIberiaMarineDeductible67 = "OK"
    End Select
End Function

Public Function CheckIberiaMarineDeductible38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineDeductible38 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaMarineDeductible38 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineDeductible38 = "REVIEW"
        Case Else
            CheckIberiaMarineDeductible38 = "OK"
    End Select
End Function

Private Function LoadIberiaMarineDeductible(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineDeductible = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadIberiaMarineDeductible = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineDeductible", Err.Number, Err.Description
    LoadIberiaMarineDeductible = False
End Function

Public Function CheckIberiaMarineDeductible48(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineDeductible48 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaMarineDeductible48 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineDeductible48 = "REVIEW"
        Case Else
            CheckIberiaMarineDeductible48 = "OK"
    End Select
End Function

Private Function LoadIberiaMarineDeductible2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineDeductible2 = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadIberiaMarineDeductible2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineDeductible2", Err.Number, Err.Description
    LoadIberiaMarineDeductible2 = False
End Function

