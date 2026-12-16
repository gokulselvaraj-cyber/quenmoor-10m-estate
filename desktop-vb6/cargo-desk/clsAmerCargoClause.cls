VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerCargoClause"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ClauseNo As String
Private m_CargoRef As String
Private m_NetAmount As Currency
Private m_VesselName As String
Private m_Remarks As String
Private m_CurrencyCode As String
Private m_LineCount As Long
Private m_PerilCode As String
Private m_CountryCode As String
Private m_GrossAmount As Currency

Public Property Get ClauseNo() As String
    ClauseNo = m_ClauseNo
End Property

Public Property Let ClauseNo(ByVal vNewValue As String)
    m_ClauseNo = vNewValue
End Property

Public Property Get CargoRef() As String
    CargoRef = m_CargoRef
End Property

Public Property Let CargoRef(ByVal vNewValue As String)
    m_CargoRef = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Private Function LoadAmerCargoClause(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoClause = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerCargoClause = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoClause", Err.Number, Err.Description
    LoadAmerCargoClause = False
End Function

Public Function CheckAmerCargoClause9(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerCargoClause9 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerCargoClause9 = "REFER"
        Case cAmount > cLimit
            CheckAmerCargoClause9 = "REVIEW"
        Case Else
            CheckAmerCargoClause9 = "OK"
    End Select
End Function

Private Function LoadAmerCargoClause2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoClause2 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerCargoClause2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoClause2", Err.Number, Err.Description
    LoadAmerCargoClause2 = False
End Function

Private Function LoadAmerCargoClause3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoClause3 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerCargoClause3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoClause3", Err.Number, Err.Description
    LoadAmerCargoClause3 = False
End Function

Private Function LoadAmerCargoClause4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoClause4 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerCargoClause4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoClause4", Err.Number, Err.Description
    LoadAmerCargoClause4 = False
End Function

Public Function CheckAmerCargoClause23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerCargoClause23 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerCargoClause23 = "REFER"
        Case cAmount > cLimit
            CheckAmerCargoClause23 = "REVIEW"
        Case Else
            CheckAmerCargoClause23 = "OK"
    End Select
End Function

Public Function CheckAmerCargoClause93(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerCargoClause93 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerCargoClause93 = "REFER"
        Case cAmount > cLimit
            CheckAmerCargoClause93 = "REVIEW"
        Case Else
            CheckAmerCargoClause93 = "OK"
    End Select
End Function

