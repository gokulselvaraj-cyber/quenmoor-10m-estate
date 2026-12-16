Attribute VB_Name = "modEmeaReinsuranceSlip"
Option Explicit

' Module modEmeaReinsuranceSlip - shared helpers for emea reinsurance slip

Private Const MAX_EMEA_REINSURANCE_SLI As Long = 1000
Private m_SlipNo As String
Private m_ReinsuranceRef As String
Private m_CountryCode As String
Private m_LineCount As String
Private m_ReserveAmount As String
Private m_PortOfDischarge As String
Private m_CreatedBy As String
Private m_Quantity As String

Public Function CheckEmeaReinsuranceSlip51(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsuranceSlip51 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaReinsuranceSlip51 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsuranceSlip51 = "REVIEW"
        Case Else
            CheckEmeaReinsuranceSlip51 = "OK"
    End Select
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function CheckEmeaReinsuranceSlip68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsuranceSlip68 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaReinsuranceSlip68 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsuranceSlip68 = "REVIEW"
        Case Else
            CheckEmeaReinsuranceSlip68 = "OK"
    End Select
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Private Function LoadEmeaReinsuranceSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_REINSURANCE_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaReinsuranceSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadEmeaReinsuranceSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaReinsuranceSlip", Err.Number, Err.Description
    LoadEmeaReinsuranceSlip = False
End Function

Public Function FormatReinsuranceRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReinsuranceRef = ""
        Exit Function
    End If
    FormatReinsuranceRef = Trim$(CStr(v))
End Function

Private Function LoadEmeaReinsuranceSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_REINSURANCE_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaReinsuranceSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadEmeaReinsuranceSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaReinsuranceSlip2", Err.Number, Err.Description
    LoadEmeaReinsuranceSlip2 = False
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckEmeaReinsuranceSlip78(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsuranceSlip78 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaReinsuranceSlip78 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsuranceSlip78 = "REVIEW"
        Case Else
            CheckEmeaReinsuranceSlip78 = "OK"
    End Select
End Function

Public Function FormatReserveAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount2 = ""
        Exit Function
    End If
    FormatReserveAmount2 = Format$(CCur(v), "#,##0.00")
End Function

