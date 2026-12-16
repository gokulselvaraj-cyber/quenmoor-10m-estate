VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerTransitPolicy"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PolicyNo As String
Private m_TransitRef As String
Private m_GrossWeightKg As Currency
Private m_SumInsured As Currency
Private m_NetAmount As Currency
Private m_Priority As Long
Private m_CargoClass As String
Private m_PortOfLoading As String
Private m_PerilCode As String
Private m_TreatyRef As String

Public Property Get PolicyNo() As String
    PolicyNo = m_PolicyNo
End Property

Public Property Let PolicyNo(ByVal vNewValue As String)
    m_PolicyNo = vNewValue
End Property

Public Property Get TransitRef() As String
    TransitRef = m_TransitRef
End Property

Public Property Let TransitRef(ByVal vNewValue As String)
    m_TransitRef = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Function CheckAmerTransitPolicy79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerTransitPolicy79 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerTransitPolicy79 = "REFER"
        Case cAmount > cLimit
            CheckAmerTransitPolicy79 = "REVIEW"
        Case Else
            CheckAmerTransitPolicy79 = "OK"
    End Select
End Function

Private Function LoadAmerTransitPolicy(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitPolicy = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadAmerTransitPolicy = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitPolicy", Err.Number, Err.Description
    LoadAmerTransitPolicy = False
End Function

Private Function LoadAmerTransitPolicy2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitPolicy2 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadAmerTransitPolicy2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitPolicy2", Err.Number, Err.Description
    LoadAmerTransitPolicy2 = False
End Function

Public Function CheckAmerTransitPolicy95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerTransitPolicy95 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerTransitPolicy95 = "REFER"
        Case cAmount > cLimit
            CheckAmerTransitPolicy95 = "REVIEW"
        Case Else
            CheckAmerTransitPolicy95 = "OK"
    End Select
End Function

Private Function LoadAmerTransitPolicy3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitPolicy3 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadAmerTransitPolicy3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitPolicy3", Err.Number, Err.Description
    LoadAmerTransitPolicy3 = False
End Function

Public Function CheckAmerTransitPolicy90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerTransitPolicy90 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerTransitPolicy90 = "REFER"
        Case cAmount > cLimit
            CheckAmerTransitPolicy90 = "REVIEW"
        Case Else
            CheckAmerTransitPolicy90 = "OK"
    End Select
End Function

Public Function CheckAmerTransitPolicy91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerTransitPolicy91 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerTransitPolicy91 = "REFER"
        Case cAmount > cLimit
            CheckAmerTransitPolicy91 = "REVIEW"
        Case Else
            CheckAmerTransitPolicy91 = "OK"
    End Select
End Function

Public Function CheckAmerTransitPolicy8(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerTransitPolicy8 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerTransitPolicy8 = "REFER"
        Case cAmount > cLimit
            CheckAmerTransitPolicy8 = "REVIEW"
        Case Else
            CheckAmerTransitPolicy8 = "OK"
    End Select
End Function

Private Function LoadAmerTransitPolicy4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitPolicy4 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadAmerTransitPolicy4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitPolicy4", Err.Number, Err.Description
    LoadAmerTransitPolicy4 = False
End Function

