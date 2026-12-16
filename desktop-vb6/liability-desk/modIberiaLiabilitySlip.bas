Attribute VB_Name = "modIberiaLiabilitySlip"
Option Explicit

' Module modIberiaLiabilitySlip - shared helpers for iberia liability slip

Private Const MAX_IBERIA_LIABILITY_SLI As Long = 500
Private m_SlipNo As String
Private m_LiabilityRef As String
Private m_NetAmount As String
Private m_BrokerRef As String
Private m_RatePct As String
Private m_SumInsured As String
Private m_ExpiryDate As String
Private m_ContactEmail As String

Public Function FormatLiabilityRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef = ""
        Exit Function
    End If
    FormatLiabilityRef = Trim$(CStr(v))
End Function

Private Function LoadIberiaLiabilitySlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilitySlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadIberiaLiabilitySlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilitySlip", Err.Number, Err.Description
    LoadIberiaLiabilitySlip = False
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Private Function LoadIberiaLiabilitySlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilitySlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadIberiaLiabilitySlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilitySlip2", Err.Number, Err.Description
    LoadIberiaLiabilitySlip2 = False
End Function

Public Function CheckIberiaLiabilitySlip64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilitySlip64 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaLiabilitySlip64 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilitySlip64 = "REVIEW"
        Case Else
            CheckIberiaLiabilitySlip64 = "OK"
    End Select
End Function

Private Function LoadIberiaLiabilitySlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilitySlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadIberiaLiabilitySlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilitySlip3", Err.Number, Err.Description
    LoadIberiaLiabilitySlip3 = False
End Function

Private Function LoadIberiaLiabilitySlip4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilitySlip4 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadIberiaLiabilitySlip4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilitySlip4", Err.Number, Err.Description
    LoadIberiaLiabilitySlip4 = False
End Function

