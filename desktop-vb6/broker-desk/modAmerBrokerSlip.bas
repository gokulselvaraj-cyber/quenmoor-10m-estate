Attribute VB_Name = "modAmerBrokerSlip"
Option Explicit

' Module modAmerBrokerSlip - shared helpers for amer broker slip

Private Const MAX_AMER_BROKER_SLIP As Long = 1000
Private m_SlipNo As String
Private m_BrokerRef As String
Private m_SumInsured As String
Private m_RatePct As String
Private m_TreatyRef As String
Private m_ExpiryDate As String
Private m_SurveyorRef As String
Private m_UpdatedTs As String

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerBrokerSlip72(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerSlip72 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerBrokerSlip72 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerSlip72 = "REVIEW"
        Case Else
            CheckAmerBrokerSlip72 = "OK"
    End Select
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatSlipNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSlipNo = ""
        Exit Function
    End If
    FormatSlipNo = Trim$(CStr(v))
End Function

Private Function LoadAmerBrokerSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadAmerBrokerSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerSlip", Err.Number, Err.Description
    LoadAmerBrokerSlip = False
End Function

Public Function CheckAmerBrokerSlip19(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerSlip19 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerBrokerSlip19 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerSlip19 = "REVIEW"
        Case Else
            CheckAmerBrokerSlip19 = "OK"
    End Select
End Function

Public Function CheckAmerBrokerSlip84(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerSlip84 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerBrokerSlip84 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerSlip84 = "REVIEW"
        Case Else
            CheckAmerBrokerSlip84 = "OK"
    End Select
End Function

Public Function CheckAmerBrokerSlip96(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerSlip96 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerBrokerSlip96 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerSlip96 = "REVIEW"
        Case Else
            CheckAmerBrokerSlip96 = "OK"
    End Select
End Function

Public Function FormatRatePct2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct2 = ""
        Exit Function
    End If
    FormatRatePct2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatRatePct3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct3 = ""
        Exit Function
    End If
    FormatRatePct3 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadAmerBrokerSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadAmerBrokerSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerSlip2", Err.Number, Err.Description
    LoadAmerBrokerSlip2 = False
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckAmerBrokerSlip15(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerSlip15 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerBrokerSlip15 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerSlip15 = "REVIEW"
        Case Else
            CheckAmerBrokerSlip15 = "OK"
    End Select
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatSlipNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSlipNo2 = ""
        Exit Function
    End If
    FormatSlipNo2 = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate2 = ""
        Exit Function
    End If
    FormatExpiryDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadAmerBrokerSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadAmerBrokerSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerSlip3", Err.Number, Err.Description
    LoadAmerBrokerSlip3 = False
End Function

