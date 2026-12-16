Attribute VB_Name = "modApacInlandCoverage"
Option Explicit

' Module modApacInlandCoverage - shared helpers for apac inland coverage

Private Const MAX_APAC_INLAND_COVERAGE As Long = 20000
Private m_CoverageNo As String
Private m_InlandRef As String
Private m_PortOfDischarge As String
Private m_RatePct As String
Private m_BrokerRef As String
Private m_ExpiryDate As String
Private m_ApprovedFlag As String
Private m_GrossAmount As String

Private Function LoadApacInlandCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadApacInlandCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandCoverage", Err.Number, Err.Description
    LoadApacInlandCoverage = False
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadApacInlandCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadApacInlandCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandCoverage2", Err.Number, Err.Description
    LoadApacInlandCoverage2 = False
End Function

Public Function FormatInlandRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef = ""
        Exit Function
    End If
    FormatInlandRef = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadApacInlandCoverage3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandCoverage3 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadApacInlandCoverage3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandCoverage3", Err.Number, Err.Description
    LoadApacInlandCoverage3 = False
End Function

Public Function CheckApacInlandCoverage14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandCoverage14 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacInlandCoverage14 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandCoverage14 = "REVIEW"
        Case Else
            CheckApacInlandCoverage14 = "OK"
    End Select
End Function

Public Function CheckApacInlandCoverage91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandCoverage91 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacInlandCoverage91 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandCoverage91 = "REVIEW"
        Case Else
            CheckApacInlandCoverage91 = "OK"
    End Select
End Function

Public Function FormatExpiryDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate2 = ""
        Exit Function
    End If
    FormatExpiryDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckApacInlandCoverage92(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandCoverage92 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacInlandCoverage92 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandCoverage92 = "REVIEW"
        Case Else
            CheckApacInlandCoverage92 = "OK"
    End Select
End Function

Public Function CheckApacInlandCoverage57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandCoverage57 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacInlandCoverage57 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandCoverage57 = "REVIEW"
        Case Else
            CheckApacInlandCoverage57 = "OK"
    End Select
End Function

Public Function FormatInlandRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef2 = ""
        Exit Function
    End If
    FormatInlandRef2 = Trim$(CStr(v))
End Function

