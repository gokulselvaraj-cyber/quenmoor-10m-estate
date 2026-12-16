VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaFleetInstalment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_InstalmentNo As String
Private m_FleetRef As String
Private m_RatePct As Currency
Private m_CountryCode As String
Private m_Remarks As String
Private m_EffectiveDate As Date
Private m_ExpiryDate As Date
Private m_LienFlag As Boolean
Private m_Quantity As Long
Private m_VoyageRef As String
Private m_TreatyRef As String
Private m_Priority As Long

Public Property Get InstalmentNo() As String
    InstalmentNo = m_InstalmentNo
End Property

Public Property Let InstalmentNo(ByVal vNewValue As String)
    m_InstalmentNo = vNewValue
End Property

Public Property Get FleetRef() As String
    FleetRef = m_FleetRef
End Property

Public Property Let FleetRef(ByVal vNewValue As String)
    m_FleetRef = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Private Function LoadEmeaFleetInstalment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_INSTALMENT WHERE INSTALMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetInstalment = False
    Else
        m_InstalmentNo = rs.Fields("INSTALMENT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadEmeaFleetInstalment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetInstalment", Err.Number, Err.Description
    LoadEmeaFleetInstalment = False
End Function

Public Function CheckEmeaFleetInstalment27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetInstalment27 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetInstalment27 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetInstalment27 = "REVIEW"
        Case Else
            CheckEmeaFleetInstalment27 = "OK"
    End Select
End Function

Public Function CheckEmeaFleetInstalment89(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetInstalment89 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaFleetInstalment89 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetInstalment89 = "REVIEW"
        Case Else
            CheckEmeaFleetInstalment89 = "OK"
    End Select
End Function

Public Function CheckEmeaFleetInstalment77(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetInstalment77 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetInstalment77 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetInstalment77 = "REVIEW"
        Case Else
            CheckEmeaFleetInstalment77 = "OK"
    End Select
End Function

Public Function CheckEmeaFleetInstalment892(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetInstalment892 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetInstalment892 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetInstalment892 = "REVIEW"
        Case Else
            CheckEmeaFleetInstalment892 = "OK"
    End Select
End Function

Private Function LoadEmeaFleetInstalment2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_INSTALMENT WHERE INSTALMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetInstalment2 = False
    Else
        m_InstalmentNo = rs.Fields("INSTALMENT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadEmeaFleetInstalment2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetInstalment2", Err.Number, Err.Description
    LoadEmeaFleetInstalment2 = False
End Function

Public Function CheckEmeaFleetInstalment62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetInstalment62 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaFleetInstalment62 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetInstalment62 = "REVIEW"
        Case Else
            CheckEmeaFleetInstalment62 = "OK"
    End Select
End Function

Public Function CheckEmeaFleetInstalment12(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetInstalment12 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaFleetInstalment12 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetInstalment12 = "REVIEW"
        Case Else
            CheckEmeaFleetInstalment12 = "OK"
    End Select
End Function

