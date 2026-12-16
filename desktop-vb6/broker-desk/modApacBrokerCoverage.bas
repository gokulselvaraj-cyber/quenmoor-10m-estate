Attribute VB_Name = "modApacBrokerCoverage"
Option Explicit

' Module modApacBrokerCoverage - shared helpers for apac broker coverage

Private Const MAX_APAC_BROKER_COVERAGE As Long = 5000
Private m_CoverageNo As String
Private m_BrokerRef As String
Private m_UpdatedTs As String
Private m_CreatedTs As String
Private m_CargoClass As String
Private m_CurrencyCode As String
Private m_SurveyorRef As String
Private m_Remarks As String

Private Function LoadApacBrokerCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_BROKER_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacBrokerCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadApacBrokerCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacBrokerCoverage", Err.Number, Err.Description
    LoadApacBrokerCoverage = False
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckApacBrokerCoverage91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacBrokerCoverage91 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacBrokerCoverage91 = "REFER"
        Case cAmount > cLimit
            CheckApacBrokerCoverage91 = "REVIEW"
        Case Else
            CheckApacBrokerCoverage91 = "OK"
    End Select
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadApacBrokerCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_BROKER_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacBrokerCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadApacBrokerCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacBrokerCoverage2", Err.Number, Err.Description
    LoadApacBrokerCoverage2 = False
End Function

Private Function LoadApacBrokerCoverage3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_BROKER_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacBrokerCoverage3 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadApacBrokerCoverage3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacBrokerCoverage3", Err.Number, Err.Description
    LoadApacBrokerCoverage3 = False
End Function

