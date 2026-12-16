VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerLiabilityDeductible"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DeductibleNo As String
Private m_LiabilityRef As String
Private m_Priority As Long
Private m_PortOfLoading As String
Private m_CreatedTs As Date
Private m_VesselName As String
Private m_TreatyRef As String
Private m_RatePct As Currency
Private m_BrokerRef As String

Public Property Get DeductibleNo() As String
    DeductibleNo = m_DeductibleNo
End Property

Public Property Let DeductibleNo(ByVal vNewValue As String)
    m_DeductibleNo = vNewValue
End Property

Public Property Get LiabilityRef() As String
    LiabilityRef = m_LiabilityRef
End Property

Public Property Let LiabilityRef(ByVal vNewValue As String)
    m_LiabilityRef = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Private Function LoadAmerLiabilityDeductible(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilityDeductible = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadAmerLiabilityDeductible = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilityDeductible", Err.Number, Err.Description
    LoadAmerLiabilityDeductible = False
End Function

Private Function LoadAmerLiabilityDeductible2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilityDeductible2 = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadAmerLiabilityDeductible2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilityDeductible2", Err.Number, Err.Description
    LoadAmerLiabilityDeductible2 = False
End Function

Public Function CheckAmerLiabilityDeductible91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilityDeductible91 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerLiabilityDeductible91 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilityDeductible91 = "REVIEW"
        Case Else
            CheckAmerLiabilityDeductible91 = "OK"
    End Select
End Function

Public Function CheckAmerLiabilityDeductible29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilityDeductible29 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerLiabilityDeductible29 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilityDeductible29 = "REVIEW"
        Case Else
            CheckAmerLiabilityDeductible29 = "OK"
    End Select
End Function

Private Function LoadAmerLiabilityDeductible3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilityDeductible3 = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadAmerLiabilityDeductible3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilityDeductible3", Err.Number, Err.Description
    LoadAmerLiabilityDeductible3 = False
End Function

Private Function LoadAmerLiabilityDeductible4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilityDeductible4 = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadAmerLiabilityDeductible4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilityDeductible4", Err.Number, Err.Description
    LoadAmerLiabilityDeductible4 = False
End Function

Private Function LoadAmerLiabilityDeductible5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilityDeductible5 = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadAmerLiabilityDeductible5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilityDeductible5", Err.Number, Err.Description
    LoadAmerLiabilityDeductible5 = False
End Function

Private Function LoadAmerLiabilityDeductible6(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilityDeductible6 = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadAmerLiabilityDeductible6 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilityDeductible6", Err.Number, Err.Description
    LoadAmerLiabilityDeductible6 = False
End Function

