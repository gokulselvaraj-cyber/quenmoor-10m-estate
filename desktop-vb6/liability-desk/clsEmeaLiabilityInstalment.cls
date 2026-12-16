VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaLiabilityInstalment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_InstalmentNo As String
Private m_LiabilityRef As String
Private m_BrokerRef As String
Private m_PerilCode As String
Private m_UpdatedTs As Date
Private m_CancelledFlag As Boolean
Private m_CountryCode As String
Private m_CargoClass As String
Private m_DeductibleAmount As Currency
Private m_ContactEmail As String
Private m_PortOfLoading As String

Public Property Get InstalmentNo() As String
    InstalmentNo = m_InstalmentNo
End Property

Public Property Let InstalmentNo(ByVal vNewValue As String)
    m_InstalmentNo = vNewValue
End Property

Public Property Get LiabilityRef() As String
    LiabilityRef = m_LiabilityRef
End Property

Public Property Let LiabilityRef(ByVal vNewValue As String)
    m_LiabilityRef = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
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

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Function CheckEmeaLiabilityInstalment98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityInstalment98 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaLiabilityInstalment98 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityInstalment98 = "REVIEW"
        Case Else
            CheckEmeaLiabilityInstalment98 = "OK"
    End Select
End Function

Private Function LoadEmeaLiabilityInstalment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_INSTALMENT WHERE INSTALMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityInstalment = False
    Else
        m_InstalmentNo = rs.Fields("INSTALMENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadEmeaLiabilityInstalment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityInstalment", Err.Number, Err.Description
    LoadEmeaLiabilityInstalment = False
End Function

Public Function CheckEmeaLiabilityInstalment53(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityInstalment53 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaLiabilityInstalment53 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityInstalment53 = "REVIEW"
        Case Else
            CheckEmeaLiabilityInstalment53 = "OK"
    End Select
End Function

Private Function LoadEmeaLiabilityInstalment2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_INSTALMENT WHERE INSTALMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityInstalment2 = False
    Else
        m_InstalmentNo = rs.Fields("INSTALMENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadEmeaLiabilityInstalment2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityInstalment2", Err.Number, Err.Description
    LoadEmeaLiabilityInstalment2 = False
End Function

Private Function LoadEmeaLiabilityInstalment3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_INSTALMENT WHERE INSTALMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityInstalment3 = False
    Else
        m_InstalmentNo = rs.Fields("INSTALMENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadEmeaLiabilityInstalment3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityInstalment3", Err.Number, Err.Description
    LoadEmeaLiabilityInstalment3 = False
End Function

