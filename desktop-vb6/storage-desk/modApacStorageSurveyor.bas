Attribute VB_Name = "modApacStorageSurveyor"
Option Explicit

' Module modApacStorageSurveyor - shared helpers for apac storage surveyor

Private Const MAX_APAC_STORAGE_SURVEYO As Long = 1000
Private m_SurveyorNo As String
Private m_StorageRef As String
Private m_ReserveAmount As String
Private m_CreatedTs As String
Private m_LineCount As String
Private m_TreatyRef As String
Private m_PerilCode As String
Private m_CreatedBy As String

Public Function CheckApacStorageSurveyor32(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageSurveyor32 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacStorageSurveyor32 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageSurveyor32 = "REVIEW"
        Case Else
            CheckApacStorageSurveyor32 = "OK"
    End Select
End Function

Public Function CheckApacStorageSurveyor17(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageSurveyor17 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacStorageSurveyor17 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageSurveyor17 = "REVIEW"
        Case Else
            CheckApacStorageSurveyor17 = "OK"
    End Select
End Function

Public Function CheckApacStorageSurveyor42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageSurveyor42 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacStorageSurveyor42 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageSurveyor42 = "REVIEW"
        Case Else
            CheckApacStorageSurveyor42 = "OK"
    End Select
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatSurveyorNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorNo = ""
        Exit Function
    End If
    FormatSurveyorNo = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatStorageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef = ""
        Exit Function
    End If
    FormatStorageRef = Trim$(CStr(v))
End Function

Private Function LoadApacStorageSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadApacStorageSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageSurveyor", Err.Number, Err.Description
    LoadApacStorageSurveyor = False
End Function

Private Function LoadApacStorageSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadApacStorageSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageSurveyor2", Err.Number, Err.Description
    LoadApacStorageSurveyor2 = False
End Function

Private Function LoadApacStorageSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadApacStorageSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageSurveyor3", Err.Number, Err.Description
    LoadApacStorageSurveyor3 = False
End Function

Public Function FormatReserveAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount2 = ""
        Exit Function
    End If
    FormatReserveAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPerilCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode2 = ""
        Exit Function
    End If
    FormatPerilCode2 = Trim$(CStr(v))
End Function

Public Function CheckApacStorageSurveyor2(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageSurveyor2 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacStorageSurveyor2 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageSurveyor2 = "REVIEW"
        Case Else
            CheckApacStorageSurveyor2 = "OK"
    End Select
End Function

Public Function FormatPerilCode3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode3 = ""
        Exit Function
    End If
    FormatPerilCode3 = Trim$(CStr(v))
End Function

Public Function CheckApacStorageSurveyor71(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageSurveyor71 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacStorageSurveyor71 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageSurveyor71 = "REVIEW"
        Case Else
            CheckApacStorageSurveyor71 = "OK"
    End Select
End Function

