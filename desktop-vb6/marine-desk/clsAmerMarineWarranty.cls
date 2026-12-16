VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerMarineWarranty"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_WarrantyNo As String
Private m_MarineRef As String
Private m_Quantity As Long
Private m_SettlementDate As Date
Private m_ReserveAmount As Currency
Private m_TreatyRef As String
Private m_CountryCode As String
Private m_SurveyorRef As String
Private m_SumInsured As Currency

Public Property Get WarrantyNo() As String
    WarrantyNo = m_WarrantyNo
End Property

Public Property Let WarrantyNo(ByVal vNewValue As String)
    m_WarrantyNo = vNewValue
End Property

Public Property Get MarineRef() As String
    MarineRef = m_MarineRef
End Property

Public Property Let MarineRef(ByVal vNewValue As String)
    m_MarineRef = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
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

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Private Function LoadAmerMarineWarranty(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineWarranty = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadAmerMarineWarranty = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineWarranty", Err.Number, Err.Description
    LoadAmerMarineWarranty = False
End Function

Public Function CheckAmerMarineWarranty54(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineWarranty54 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerMarineWarranty54 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineWarranty54 = "REVIEW"
        Case Else
            CheckAmerMarineWarranty54 = "OK"
    End Select
End Function

