VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerStorageStatement"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_StatementNo As String
Private m_StorageRef As String
Private m_StatusCode As String
Private m_RatePct As Currency
Private m_VoyageRef As String
Private m_ReserveAmount As Currency
Private m_GrossAmount As Currency
Private m_EffectiveDate As Date
Private m_Priority As Long
Private m_TreatyRef As String

Public Property Get StatementNo() As String
    StatementNo = m_StatementNo
End Property

Public Property Let StatementNo(ByVal vNewValue As String)
    m_StatementNo = vNewValue
End Property

Public Property Get StorageRef() As String
    StorageRef = m_StorageRef
End Property

Public Property Let StorageRef(ByVal vNewValue As String)
    m_StorageRef = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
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

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Private Function LoadAmerStorageStatement(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageStatement = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerStorageStatement = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageStatement", Err.Number, Err.Description
    LoadAmerStorageStatement = False
End Function

Public Function CheckAmerStorageStatement23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageStatement23 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerStorageStatement23 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageStatement23 = "REVIEW"
        Case Else
            CheckAmerStorageStatement23 = "OK"
    End Select
End Function

Private Function LoadAmerStorageStatement2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageStatement2 = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerStorageStatement2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageStatement2", Err.Number, Err.Description
    LoadAmerStorageStatement2 = False
End Function

Public Function CheckAmerStorageStatement26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageStatement26 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerStorageStatement26 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageStatement26 = "REVIEW"
        Case Else
            CheckAmerStorageStatement26 = "OK"
    End Select
End Function

Private Function LoadAmerStorageStatement3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageStatement3 = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerStorageStatement3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageStatement3", Err.Number, Err.Description
    LoadAmerStorageStatement3 = False
End Function

Private Function LoadAmerStorageStatement4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageStatement4 = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerStorageStatement4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageStatement4", Err.Number, Err.Description
    LoadAmerStorageStatement4 = False
End Function

Public Function CheckAmerStorageStatement61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageStatement61 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerStorageStatement61 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageStatement61 = "REVIEW"
        Case Else
            CheckAmerStorageStatement61 = "OK"
    End Select
End Function

Private Function LoadAmerStorageStatement5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageStatement5 = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerStorageStatement5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageStatement5", Err.Number, Err.Description
    LoadAmerStorageStatement5 = False
End Function

