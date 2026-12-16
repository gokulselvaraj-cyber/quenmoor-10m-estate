VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsMarineClause"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ClauseNo As String
Private m_MarineRef As String
Private m_PortOfLoading As String
Private m_CreatedTs As Date
Private m_NetAmount As Currency
Private m_TreatyRef As String
Private m_GrossWeightKg As Currency
Private m_CargoClass As String
Private m_CreatedBy As String
Private m_DeductibleAmount As Currency

Public Property Get ClauseNo() As String
    ClauseNo = m_ClauseNo
End Property

Public Property Let ClauseNo(ByVal vNewValue As String)
    m_ClauseNo = vNewValue
End Property

Public Property Get MarineRef() As String
    MarineRef = m_MarineRef
End Property

Public Property Let MarineRef(ByVal vNewValue As String)
    m_MarineRef = vNewValue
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

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Function CheckMarineClause91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckMarineClause91 = "INVALID"
        Case cAmount > cLimit * 2
            CheckMarineClause91 = "REFER"
        Case cAmount > cLimit
            CheckMarineClause91 = "REVIEW"
        Case Else
            CheckMarineClause91 = "OK"
    End Select
End Function

Private Function LoadMarineClause(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineClause = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadMarineClause = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineClause", Err.Number, Err.Description
    LoadMarineClause = False
End Function

Private Function LoadMarineClause2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineClause2 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadMarineClause2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineClause2", Err.Number, Err.Description
    LoadMarineClause2 = False
End Function

Public Function CheckMarineClause28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckMarineClause28 = "INVALID"
        Case cAmount > cLimit * 3
            CheckMarineClause28 = "REFER"
        Case cAmount > cLimit
            CheckMarineClause28 = "REVIEW"
        Case Else
            CheckMarineClause28 = "OK"
    End Select
End Function

Private Function LoadMarineClause3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineClause3 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadMarineClause3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineClause3", Err.Number, Err.Description
    LoadMarineClause3 = False
End Function

Private Function LoadMarineClause4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineClause4 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadMarineClause4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineClause4", Err.Number, Err.Description
    LoadMarineClause4 = False
End Function

