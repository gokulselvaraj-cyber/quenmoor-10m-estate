VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicTransitPremium"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PremiumNo As String
Private m_TransitRef As String
Private m_Priority As Long
Private m_CreatedBy As String
Private m_SumInsured As Currency
Private m_LienFlag As Boolean
Private m_VesselName As String
Private m_ReserveAmount As Currency
Private m_PerilCode As String
Private m_CreatedTs As Date
Private m_SettlementDate As Date

Public Property Get PremiumNo() As String
    PremiumNo = m_PremiumNo
End Property

Public Property Let PremiumNo(ByVal vNewValue As String)
    m_PremiumNo = vNewValue
End Property

Public Property Get TransitRef() As String
    TransitRef = m_TransitRef
End Property

Public Property Let TransitRef(ByVal vNewValue As String)
    m_TransitRef = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Function CheckNordicTransitPremium53(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitPremium53 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicTransitPremium53 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitPremium53 = "REVIEW"
        Case Else
            CheckNordicTransitPremium53 = "OK"
    End Select
End Function

Public Function CheckNordicTransitPremium64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitPremium64 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicTransitPremium64 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitPremium64 = "REVIEW"
        Case Else
            CheckNordicTransitPremium64 = "OK"
    End Select
End Function

Private Function LoadNordicTransitPremium(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitPremium = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadNordicTransitPremium = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitPremium", Err.Number, Err.Description
    LoadNordicTransitPremium = False
End Function

Public Function CheckNordicTransitPremium81(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitPremium81 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicTransitPremium81 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitPremium81 = "REVIEW"
        Case Else
            CheckNordicTransitPremium81 = "OK"
    End Select
End Function

Private Function LoadNordicTransitPremium2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitPremium2 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadNordicTransitPremium2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitPremium2", Err.Number, Err.Description
    LoadNordicTransitPremium2 = False
End Function

