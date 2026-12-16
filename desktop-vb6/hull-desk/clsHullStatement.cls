VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsHullStatement"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_StatementNo As String
Private m_HullRef As String
Private m_RatePct As Currency
Private m_CreatedBy As String
Private m_PortOfDischarge As String
Private m_TreatyRef As String
Private m_TaxAmount As Currency
Private m_ReserveAmount As Currency
Private m_VesselName As String
Private m_CreatedTs As Date
Private m_CountryCode As String
Private m_CargoClass As String

Public Property Get StatementNo() As String
    StatementNo = m_StatementNo
End Property

Public Property Let StatementNo(ByVal vNewValue As String)
    m_StatementNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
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

Private Function LoadHullStatement(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullStatement = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadHullStatement = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullStatement", Err.Number, Err.Description
    LoadHullStatement = False
End Function

Private Function LoadHullStatement2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullStatement2 = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadHullStatement2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullStatement2", Err.Number, Err.Description
    LoadHullStatement2 = False
End Function

Private Function LoadHullStatement3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullStatement3 = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadHullStatement3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullStatement3", Err.Number, Err.Description
    LoadHullStatement3 = False
End Function

Private Function LoadHullStatement4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullStatement4 = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadHullStatement4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullStatement4", Err.Number, Err.Description
    LoadHullStatement4 = False
End Function

Private Function LoadHullStatement5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullStatement5 = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadHullStatement5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullStatement5", Err.Number, Err.Description
    LoadHullStatement5 = False
End Function

