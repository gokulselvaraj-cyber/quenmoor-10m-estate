Attribute VB_Name = "modApacMarineSlip"
Option Explicit

' Module modApacMarineSlip - shared helpers for apac marine slip

Private Const MAX_APAC_MARINE_SLIP As Long = 5000
Private m_SlipNo As String
Private m_MarineRef As String
Private m_CancelledFlag As String
Private m_SurveyorRef As String
Private m_DeductibleAmount As String
Private m_NetAmount As String
Private m_PortOfDischarge As String
Private m_CurrencyCode As String

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function CheckApacMarineSlip86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacMarineSlip86 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacMarineSlip86 = "REFER"
        Case cAmount > cLimit
            CheckApacMarineSlip86 = "REVIEW"
        Case Else
            CheckApacMarineSlip86 = "OK"
    End Select
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Private Function LoadApacMarineSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_MARINE_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacMarineSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadApacMarineSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacMarineSlip", Err.Number, Err.Description
    LoadApacMarineSlip = False
End Function

Public Function FormatMarineRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef = ""
        Exit Function
    End If
    FormatMarineRef = Trim$(CStr(v))
End Function

Private Function LoadApacMarineSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_MARINE_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacMarineSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadApacMarineSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacMarineSlip2", Err.Number, Err.Description
    LoadApacMarineSlip2 = False
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatMarineRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef2 = ""
        Exit Function
    End If
    FormatMarineRef2 = Trim$(CStr(v))
End Function

Public Function CheckApacMarineSlip87(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacMarineSlip87 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacMarineSlip87 = "REFER"
        Case cAmount > cLimit
            CheckApacMarineSlip87 = "REVIEW"
        Case Else
            CheckApacMarineSlip87 = "OK"
    End Select
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function FormatNetAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount2 = ""
        Exit Function
    End If
    FormatNetAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatMarineRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef3 = ""
        Exit Function
    End If
    FormatMarineRef3 = Trim$(CStr(v))
End Function

Public Function FormatNetAmount3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount3 = ""
        Exit Function
    End If
    FormatNetAmount3 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function FormatStatusCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode2 = ""
        Exit Function
    End If
    FormatStatusCode2 = Trim$(CStr(v))
End Function

Private Function LoadApacMarineSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_MARINE_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacMarineSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadApacMarineSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacMarineSlip3", Err.Number, Err.Description
    LoadApacMarineSlip3 = False
End Function

Public Function FormatMarineRef4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef4 = ""
        Exit Function
    End If
    FormatMarineRef4 = Trim$(CStr(v))
End Function

Public Function FormatTreatyRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef2 = ""
        Exit Function
    End If
    FormatTreatyRef2 = Trim$(CStr(v))
End Function

Public Function FormatStatusCode3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode3 = ""
        Exit Function
    End If
    FormatStatusCode3 = Trim$(CStr(v))
End Function

