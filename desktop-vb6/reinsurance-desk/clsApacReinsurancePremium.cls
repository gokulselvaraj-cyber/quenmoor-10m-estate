VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacReinsurancePremium"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PremiumNo As String
Private m_ReinsuranceRef As String
Private m_ExpiryDate As Date
Private m_TreatyRef As String
Private m_BrokerRef As String
Private m_SurveyorRef As String
Private m_RatePct As Currency
Private m_CargoClass As String
Private m_SumInsured As Currency
Private m_Quantity As Long
Private m_PerilCode As String
Private m_VoyageRef As String

Public Property Get PremiumNo() As String
    PremiumNo = m_PremiumNo
End Property

Public Property Let PremiumNo(ByVal vNewValue As String)
    m_PremiumNo = vNewValue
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

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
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

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Private Function LoadApacReinsurancePremium(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsurancePremium = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadApacReinsurancePremium = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsurancePremium", Err.Number, Err.Description
    LoadApacReinsurancePremium = False
End Function

Public Function CheckApacReinsurancePremium18(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsurancePremium18 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacReinsurancePremium18 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsurancePremium18 = "REVIEW"
        Case Else
            CheckApacReinsurancePremium18 = "OK"
    End Select
End Function

Public Function CheckApacReinsurancePremium68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsurancePremium68 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacReinsurancePremium68 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsurancePremium68 = "REVIEW"
        Case Else
            CheckApacReinsurancePremium68 = "OK"
    End Select
End Function

Public Function CheckApacReinsurancePremium99(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsurancePremium99 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacReinsurancePremium99 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsurancePremium99 = "REVIEW"
        Case Else
            CheckApacReinsurancePremium99 = "OK"
    End Select
End Function

Private Function LoadApacReinsurancePremium2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsurancePremium2 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadApacReinsurancePremium2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsurancePremium2", Err.Number, Err.Description
    LoadApacReinsurancePremium2 = False
End Function

Private Function LoadApacReinsurancePremium3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsurancePremium3 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadApacReinsurancePremium3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsurancePremium3", Err.Number, Err.Description
    LoadApacReinsurancePremium3 = False
End Function

Private Function LoadApacReinsurancePremium4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsurancePremium4 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadApacReinsurancePremium4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsurancePremium4", Err.Number, Err.Description
    LoadApacReinsurancePremium4 = False
End Function

