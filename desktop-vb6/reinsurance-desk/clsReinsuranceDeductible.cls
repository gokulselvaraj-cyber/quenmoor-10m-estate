VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsReinsuranceDeductible"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DeductibleNo As String
Private m_ReinsuranceRef As String
Private m_PerilCode As String
Private m_ContainerCount As Long
Private m_DeductibleAmount As Currency
Private m_CountryCode As String
Private m_NetAmount As Currency
Private m_ApprovedFlag As Boolean
Private m_VesselName As String
Private m_Quantity As Long
Private m_RatePct As Currency
Private m_ReserveAmount As Currency

Public Property Get DeductibleNo() As String
    DeductibleNo = m_DeductibleNo
End Property

Public Property Let DeductibleNo(ByVal vNewValue As String)
    m_DeductibleNo = vNewValue
End Property

Public Property Get ReinsuranceRef() As String
    ReinsuranceRef = m_ReinsuranceRef
End Property

Public Property Let ReinsuranceRef(ByVal vNewValue As String)
    m_ReinsuranceRef = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Function CheckReinsuranceDeductible84(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceDeductible84 = "INVALID"
        Case cAmount > cLimit * 3
            CheckReinsuranceDeductible84 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceDeductible84 = "REVIEW"
        Case Else
            CheckReinsuranceDeductible84 = "OK"
    End Select
End Function

Private Function LoadReinsuranceDeductible(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceDeductible = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadReinsuranceDeductible = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceDeductible", Err.Number, Err.Description
    LoadReinsuranceDeductible = False
End Function

Public Function CheckReinsuranceDeductible13(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceDeductible13 = "INVALID"
        Case cAmount > cLimit * 2
            CheckReinsuranceDeductible13 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceDeductible13 = "REVIEW"
        Case Else
            CheckReinsuranceDeductible13 = "OK"
    End Select
End Function

Public Function CheckReinsuranceDeductible20(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceDeductible20 = "INVALID"
        Case cAmount > cLimit * 5
            CheckReinsuranceDeductible20 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceDeductible20 = "REVIEW"
        Case Else
            CheckReinsuranceDeductible20 = "OK"
    End Select
End Function

Public Function CheckReinsuranceDeductible85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceDeductible85 = "INVALID"
        Case cAmount > cLimit * 2
            CheckReinsuranceDeductible85 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceDeductible85 = "REVIEW"
        Case Else
            CheckReinsuranceDeductible85 = "OK"
    End Select
End Function

Public Function CheckReinsuranceDeductible49(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceDeductible49 = "INVALID"
        Case cAmount > cLimit * 5
            CheckReinsuranceDeductible49 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceDeductible49 = "REVIEW"
        Case Else
            CheckReinsuranceDeductible49 = "OK"
    End Select
End Function

Public Function CheckReinsuranceDeductible89(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceDeductible89 = "INVALID"
        Case cAmount > cLimit * 5
            CheckReinsuranceDeductible89 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceDeductible89 = "REVIEW"
        Case Else
            CheckReinsuranceDeductible89 = "OK"
    End Select
End Function

Public Function CheckReinsuranceDeductible41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceDeductible41 = "INVALID"
        Case cAmount > cLimit * 5
            CheckReinsuranceDeductible41 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceDeductible41 = "REVIEW"
        Case Else
            CheckReinsuranceDeductible41 = "OK"
    End Select
End Function

Public Function CheckReinsuranceDeductible33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceDeductible33 = "INVALID"
        Case cAmount > cLimit * 5
            CheckReinsuranceDeductible33 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceDeductible33 = "REVIEW"
        Case Else
            CheckReinsuranceDeductible33 = "OK"
    End Select
End Function

