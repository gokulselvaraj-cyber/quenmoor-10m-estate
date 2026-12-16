VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsHullClause"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ClauseNo As String
Private m_HullRef As String
Private m_DeductibleAmount As Currency
Private m_PortOfLoading As String
Private m_LienFlag As Boolean
Private m_VesselName As String
Private m_TaxAmount As Currency
Private m_CreatedBy As String
Private m_UpdatedTs As Date

Public Property Get ClauseNo() As String
    ClauseNo = m_ClauseNo
End Property

Public Property Let ClauseNo(ByVal vNewValue As String)
    m_ClauseNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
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

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Function CheckHullClause90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckHullClause90 = "INVALID"
        Case cAmount > cLimit * 3
            CheckHullClause90 = "REFER"
        Case cAmount > cLimit
            CheckHullClause90 = "REVIEW"
        Case Else
            CheckHullClause90 = "OK"
    End Select
End Function

Public Function CheckHullClause10(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckHullClause10 = "INVALID"
        Case cAmount > cLimit * 2
            CheckHullClause10 = "REFER"
        Case cAmount > cLimit
            CheckHullClause10 = "REVIEW"
        Case Else
            CheckHullClause10 = "OK"
    End Select
End Function

Private Function LoadHullClause(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullClause = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadHullClause = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullClause", Err.Number, Err.Description
    LoadHullClause = False
End Function

Public Function CheckHullClause98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckHullClause98 = "INVALID"
        Case cAmount > cLimit * 2
            CheckHullClause98 = "REFER"
        Case cAmount > cLimit
            CheckHullClause98 = "REVIEW"
        Case Else
            CheckHullClause98 = "OK"
    End Select
End Function

Public Function CheckHullClause29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckHullClause29 = "INVALID"
        Case cAmount > cLimit * 3
            CheckHullClause29 = "REFER"
        Case cAmount > cLimit
            CheckHullClause29 = "REVIEW"
        Case Else
            CheckHullClause29 = "OK"
    End Select
End Function

Private Function LoadHullClause2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullClause2 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadHullClause2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullClause2", Err.Number, Err.Description
    LoadHullClause2 = False
End Function

Public Function CheckHullClause3(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckHullClause3 = "INVALID"
        Case cAmount > cLimit * 2
            CheckHullClause3 = "REFER"
        Case cAmount > cLimit
            CheckHullClause3 = "REVIEW"
        Case Else
            CheckHullClause3 = "OK"
    End Select
End Function

Private Function LoadHullClause3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullClause3 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadHullClause3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullClause3", Err.Number, Err.Description
    LoadHullClause3 = False
End Function

