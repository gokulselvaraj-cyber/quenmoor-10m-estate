Attribute VB_Name = "modNordicProjectSlip"
Option Explicit

' Module modNordicProjectSlip - shared helpers for nordic project slip

Private Const MAX_NORDIC_PROJECT_SLIP As Long = 5000
Private m_SlipNo As String
Private m_ProjectRef As String
Private m_StatusCode As String
Private m_CreatedTs As String
Private m_LineCount As String
Private m_ReserveAmount As String
Private m_SettlementDate As String
Private m_TreatyRef As String

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckNordicProjectSlip66(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectSlip66 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicProjectSlip66 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectSlip66 = "REVIEW"
        Case Else
            CheckNordicProjectSlip66 = "OK"
    End Select
End Function

Public Function FormatVoyageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef2 = ""
        Exit Function
    End If
    FormatVoyageRef2 = Trim$(CStr(v))
End Function

Private Function LoadNordicProjectSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadNordicProjectSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectSlip", Err.Number, Err.Description
    LoadNordicProjectSlip = False
End Function

Public Function FormatQuantity2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity2 = ""
        Exit Function
    End If
    FormatQuantity2 = Trim$(CStr(v))
End Function

Public Function CheckNordicProjectSlip37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectSlip37 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicProjectSlip37 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectSlip37 = "REVIEW"
        Case Else
            CheckNordicProjectSlip37 = "OK"
    End Select
End Function

Public Function FormatSettlementDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate2 = ""
        Exit Function
    End If
    FormatSettlementDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Private Function LoadNordicProjectSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadNordicProjectSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectSlip2", Err.Number, Err.Description
    LoadNordicProjectSlip2 = False
End Function

Public Function FormatQuantity3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity3 = ""
        Exit Function
    End If
    FormatQuantity3 = Trim$(CStr(v))
End Function

Private Function LoadNordicProjectSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadNordicProjectSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectSlip3", Err.Number, Err.Description
    LoadNordicProjectSlip3 = False
End Function

Public Function FormatStatusCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode2 = ""
        Exit Function
    End If
    FormatStatusCode2 = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function CheckNordicProjectSlip18(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectSlip18 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicProjectSlip18 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectSlip18 = "REVIEW"
        Case Else
            CheckNordicProjectSlip18 = "OK"
    End Select
End Function

Public Function FormatBrokerRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef2 = ""
        Exit Function
    End If
    FormatBrokerRef2 = Trim$(CStr(v))
End Function

