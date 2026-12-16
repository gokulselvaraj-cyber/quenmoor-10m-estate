VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacStoragePremium"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PremiumNo As String
Private m_StorageRef As String
Private m_Remarks As String
Private m_LienFlag As Boolean
Private m_LineCount As Long
Private m_PortOfLoading As String
Private m_ContactEmail As String
Private m_CountryCode As String
Private m_RatePct As Currency
Private m_GrossAmount As Currency
Private m_CurrencyCode As String
Private m_SurveyorRef As String
Private m_Quantity As Long

Public Property Get PremiumNo() As String
    PremiumNo = m_PremiumNo
End Property

Public Property Let PremiumNo(ByVal vNewValue As String)
    m_PremiumNo = vNewValue
End Property

Public Property Get StorageRef() As String
    StorageRef = m_StorageRef
End Property

Public Property Let StorageRef(ByVal vNewValue As String)
    m_StorageRef = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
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

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Function CheckApacStoragePremium10(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacStoragePremium10 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacStoragePremium10 = "REFER"
        Case cAmount > cLimit
            CheckApacStoragePremium10 = "REVIEW"
        Case Else
            CheckApacStoragePremium10 = "OK"
    End Select
End Function

Public Function CheckApacStoragePremium27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacStoragePremium27 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacStoragePremium27 = "REFER"
        Case cAmount > cLimit
            CheckApacStoragePremium27 = "REVIEW"
        Case Else
            CheckApacStoragePremium27 = "OK"
    End Select
End Function

Private Function LoadApacStoragePremium(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStoragePremium = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadApacStoragePremium = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStoragePremium", Err.Number, Err.Description
    LoadApacStoragePremium = False
End Function

Public Function CheckApacStoragePremium272(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacStoragePremium272 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacStoragePremium272 = "REFER"
        Case cAmount > cLimit
            CheckApacStoragePremium272 = "REVIEW"
        Case Else
            CheckApacStoragePremium272 = "OK"
    End Select
End Function

Private Function LoadApacStoragePremium2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStoragePremium2 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadApacStoragePremium2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStoragePremium2", Err.Number, Err.Description
    LoadApacStoragePremium2 = False
End Function

Public Function CheckApacStoragePremium52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacStoragePremium52 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacStoragePremium52 = "REFER"
        Case cAmount > cLimit
            CheckApacStoragePremium52 = "REVIEW"
        Case Else
            CheckApacStoragePremium52 = "OK"
    End Select
End Function

Public Function CheckApacStoragePremium522(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacStoragePremium522 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacStoragePremium522 = "REFER"
        Case cAmount > cLimit
            CheckApacStoragePremium522 = "REVIEW"
        Case Else
            CheckApacStoragePremium522 = "OK"
    End Select
End Function

