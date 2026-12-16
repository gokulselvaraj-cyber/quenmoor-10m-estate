Attribute VB_Name = "modIberiaStorageSurveyor"
Option Explicit

' Module modIberiaStorageSurveyor - shared helpers for iberia storage surveyor

Private Const MAX_IBERIA_STORAGE_SURVE As Long = 1000
Private m_SurveyorNo As String
Private m_StorageRef As String
Private m_CurrencyCode As String
Private m_SurveyorRef As String
Private m_Quantity As String
Private m_ApprovedFlag As String
Private m_CreatedTs As String
Private m_SumInsured As String

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatSumInsured2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured2 = ""
        Exit Function
    End If
    FormatSumInsured2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckIberiaStorageSurveyor84(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageSurveyor84 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaStorageSurveyor84 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageSurveyor84 = "REVIEW"
        Case Else
            CheckIberiaStorageSurveyor84 = "OK"
    End Select
End Function

Public Function CheckIberiaStorageSurveyor63(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageSurveyor63 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaStorageSurveyor63 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageSurveyor63 = "REVIEW"
        Case Else
            CheckIberiaStorageSurveyor63 = "OK"
    End Select
End Function

Public Function CheckIberiaStorageSurveyor47(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageSurveyor47 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaStorageSurveyor47 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageSurveyor47 = "REVIEW"
        Case Else
            CheckIberiaStorageSurveyor47 = "OK"
    End Select
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function CheckIberiaStorageSurveyor40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageSurveyor40 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaStorageSurveyor40 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageSurveyor40 = "REVIEW"
        Case Else
            CheckIberiaStorageSurveyor40 = "OK"
    End Select
End Function

Private Function LoadIberiaStorageSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_STORAGE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaStorageSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadIberiaStorageSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaStorageSurveyor", Err.Number, Err.Description
    LoadIberiaStorageSurveyor = False
End Function

Private Function LoadIberiaStorageSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_STORAGE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaStorageSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadIberiaStorageSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaStorageSurveyor2", Err.Number, Err.Description
    LoadIberiaStorageSurveyor2 = False
End Function

Public Function CheckIberiaStorageSurveyor22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageSurveyor22 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaStorageSurveyor22 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageSurveyor22 = "REVIEW"
        Case Else
            CheckIberiaStorageSurveyor22 = "OK"
    End Select
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Private Function LoadIberiaStorageSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_STORAGE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaStorageSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadIberiaStorageSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaStorageSurveyor3", Err.Number, Err.Description
    LoadIberiaStorageSurveyor3 = False
End Function

