Attribute VB_Name = "modIberiaInlandAccumulation"
Option Explicit

' Module modIberiaInlandAccumulation - shared helpers for iberia inland accumulation

Private Const MAX_IBERIA_INLAND_ACCUMU As Long = 1000
Private m_AccumulationNo As String
Private m_InlandRef As String
Private m_LineCount As String
Private m_CancelledFlag As String
Private m_Remarks As String
Private m_ReserveAmount As String
Private m_CurrencyCode As String
Private m_GrossAmount As String

Private Function LoadIberiaInlandAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_INLAND_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaInlandAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadIberiaInlandAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaInlandAccumulation", Err.Number, Err.Description
    LoadIberiaInlandAccumulation = False
End Function

Private Function LoadIberiaInlandAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_INLAND_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaInlandAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadIberiaInlandAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaInlandAccumulation2", Err.Number, Err.Description
    LoadIberiaInlandAccumulation2 = False
End Function

Private Function LoadIberiaInlandAccumulation3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_INLAND_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaInlandAccumulation3 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadIberiaInlandAccumulation3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaInlandAccumulation3", Err.Number, Err.Description
    LoadIberiaInlandAccumulation3 = False
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function CheckIberiaInlandAccumulation81(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandAccumulation81 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaInlandAccumulation81 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandAccumulation81 = "REVIEW"
        Case Else
            CheckIberiaInlandAccumulation81 = "OK"
    End Select
End Function

Public Function FormatLineCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount2 = ""
        Exit Function
    End If
    FormatLineCount2 = Trim$(CStr(v))
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function CheckIberiaInlandAccumulation72(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandAccumulation72 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaInlandAccumulation72 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandAccumulation72 = "REVIEW"
        Case Else
            CheckIberiaInlandAccumulation72 = "OK"
    End Select
End Function

Public Function CheckIberiaInlandAccumulation63(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandAccumulation63 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaInlandAccumulation63 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandAccumulation63 = "REVIEW"
        Case Else
            CheckIberiaInlandAccumulation63 = "OK"
    End Select
End Function

Public Function FormatInlandRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef = ""
        Exit Function
    End If
    FormatInlandRef = Trim$(CStr(v))
End Function

Public Function FormatRemarks2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks2 = ""
        Exit Function
    End If
    FormatRemarks2 = Trim$(CStr(v))
End Function

Public Function CheckIberiaInlandAccumulation49(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandAccumulation49 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaInlandAccumulation49 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandAccumulation49 = "REVIEW"
        Case Else
            CheckIberiaInlandAccumulation49 = "OK"
    End Select
End Function

