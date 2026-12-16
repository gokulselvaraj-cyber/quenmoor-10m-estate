VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaFleetLimit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_LimitNo As String
Private m_FleetRef As String
Private m_SurveyorRef As String
Private m_EffectiveDate As Date
Private m_ReserveAmount As Currency
Private m_Quantity As Long
Private m_CountryCode As String
Private m_LienFlag As Boolean
Private m_GrossWeightKg As Currency

Public Property Get LimitNo() As String
    LimitNo = m_LimitNo
End Property

Public Property Let LimitNo(ByVal vNewValue As String)
    m_LimitNo = vNewValue
End Property

Public Property Get FleetRef() As String
    FleetRef = m_FleetRef
End Property

Public Property Let FleetRef(ByVal vNewValue As String)
    m_FleetRef = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Function CheckEmeaFleetLimit29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetLimit29 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetLimit29 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetLimit29 = "REVIEW"
        Case Else
            CheckEmeaFleetLimit29 = "OK"
    End Select
End Function

Private Function LoadEmeaFleetLimit(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_LIMIT WHERE LIMIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetLimit = False
    Else
        m_LimitNo = rs.Fields("LIMIT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadEmeaFleetLimit = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetLimit", Err.Number, Err.Description
    LoadEmeaFleetLimit = False
End Function

