Attribute VB_Name = "modEmeaLiabilitySlip"
Option Explicit

' Module modEmeaLiabilitySlip - shared helpers for emea liability slip

Private Const MAX_EMEA_LIABILITY_SLIP As Long = 5000
Private m_SlipNo As String
Private m_LiabilityRef As String
Private m_PortOfLoading As String
Private m_CountryCode As String
Private m_VoyageRef As String
Private m_RatePct As String
Private m_NetAmount As String
Private m_Remarks As String

Private Function LoadEmeaLiabilitySlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilitySlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadEmeaLiabilitySlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilitySlip", Err.Number, Err.Description
    LoadEmeaLiabilitySlip = False
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPerilCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode2 = ""
        Exit Function
    End If
    FormatPerilCode2 = Trim$(CStr(v))
End Function

Public Function FormatNetAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount2 = ""
        Exit Function
    End If
    FormatNetAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPerilCode3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode3 = ""
        Exit Function
    End If
    FormatPerilCode3 = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPerilCode4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode4 = ""
        Exit Function
    End If
    FormatPerilCode4 = Trim$(CStr(v))
End Function

Public Function CheckEmeaLiabilitySlip42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilitySlip42 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaLiabilitySlip42 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilitySlip42 = "REVIEW"
        Case Else
            CheckEmeaLiabilitySlip42 = "OK"
    End Select
End Function

Private Function LoadEmeaLiabilitySlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilitySlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadEmeaLiabilitySlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilitySlip2", Err.Number, Err.Description
    LoadEmeaLiabilitySlip2 = False
End Function

Public Function CheckEmeaLiabilitySlip67(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilitySlip67 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaLiabilitySlip67 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilitySlip67 = "REVIEW"
        Case Else
            CheckEmeaLiabilitySlip67 = "OK"
    End Select
End Function

Private Function LoadEmeaLiabilitySlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilitySlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadEmeaLiabilitySlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilitySlip3", Err.Number, Err.Description
    LoadEmeaLiabilitySlip3 = False
End Function

Public Function FormatPerilCode5(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode5 = ""
        Exit Function
    End If
    FormatPerilCode5 = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadEmeaLiabilitySlip4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilitySlip4 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadEmeaLiabilitySlip4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilitySlip4", Err.Number, Err.Description
    LoadEmeaLiabilitySlip4 = False
End Function

