VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacHullStatement"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_StatementNo As String
Private m_HullRef As String
Private m_CreatedBy As String
Private m_Quantity As Long
Private m_ContainerCount As Long
Private m_LineCount As Long
Private m_SettlementDate As Date
Private m_RatePct As Currency
Private m_VoyageRef As String
Private m_CancelledFlag As Boolean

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

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Function CheckApacHullStatement93(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacHullStatement93 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacHullStatement93 = "REFER"
        Case cAmount > cLimit
            CheckApacHullStatement93 = "REVIEW"
        Case Else
            CheckApacHullStatement93 = "OK"
    End Select
End Function

Public Function CheckApacHullStatement38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacHullStatement38 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacHullStatement38 = "REFER"
        Case cAmount > cLimit
            CheckApacHullStatement38 = "REVIEW"
        Case Else
            CheckApacHullStatement38 = "OK"
    End Select
End Function

Public Function CheckApacHullStatement79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacHullStatement79 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacHullStatement79 = "REFER"
        Case cAmount > cLimit
            CheckApacHullStatement79 = "REVIEW"
        Case Else
            CheckApacHullStatement79 = "OK"
    End Select
End Function

Public Function CheckApacHullStatement28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacHullStatement28 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacHullStatement28 = "REFER"
        Case cAmount > cLimit
            CheckApacHullStatement28 = "REVIEW"
        Case Else
            CheckApacHullStatement28 = "OK"
    End Select
End Function

Private Function LoadApacHullStatement(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullStatement = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadApacHullStatement = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullStatement", Err.Number, Err.Description
    LoadApacHullStatement = False
End Function

Private Function LoadApacHullStatement2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullStatement2 = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadApacHullStatement2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullStatement2", Err.Number, Err.Description
    LoadApacHullStatement2 = False
End Function

