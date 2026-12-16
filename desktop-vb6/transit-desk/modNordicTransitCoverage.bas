Attribute VB_Name = "modNordicTransitCoverage"
Option Explicit

' Module modNordicTransitCoverage - shared helpers for nordic transit coverage

Private Const MAX_NORDIC_TRANSIT_COVER As Long = 5000
Private m_CoverageNo As String
Private m_TransitRef As String
Private m_UpdatedTs As String
Private m_ApprovedFlag As String
Private m_PortOfLoading As String
Private m_SurveyorRef As String
Private m_CancelledFlag As String
Private m_RatePct As String

Public Function FormatTransitRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTransitRef = ""
        Exit Function
    End If
    FormatTransitRef = Trim$(CStr(v))
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatCancelledFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag2 = ""
        Exit Function
    End If
    FormatCancelledFlag2 = Trim$(CStr(v))
End Function

Public Function CheckNordicTransitCoverage15(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitCoverage15 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicTransitCoverage15 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitCoverage15 = "REVIEW"
        Case Else
            CheckNordicTransitCoverage15 = "OK"
    End Select
End Function

Public Function FormatPortOfLoading2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading2 = ""
        Exit Function
    End If
    FormatPortOfLoading2 = Trim$(CStr(v))
End Function

Public Function FormatCoverageNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo = ""
        Exit Function
    End If
    FormatCoverageNo = Trim$(CStr(v))
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicTransitCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicTransitCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitCoverage", Err.Number, Err.Description
    LoadNordicTransitCoverage = False
End Function

Public Function FormatPortOfLoading3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading3 = ""
        Exit Function
    End If
    FormatPortOfLoading3 = Trim$(CStr(v))
End Function

Public Function CheckNordicTransitCoverage19(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitCoverage19 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicTransitCoverage19 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitCoverage19 = "REVIEW"
        Case Else
            CheckNordicTransitCoverage19 = "OK"
    End Select
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatCoverageNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo2 = ""
        Exit Function
    End If
    FormatCoverageNo2 = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadNordicTransitCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicTransitCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitCoverage2", Err.Number, Err.Description
    LoadNordicTransitCoverage2 = False
End Function

Public Function CheckNordicTransitCoverage43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitCoverage43 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicTransitCoverage43 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitCoverage43 = "REVIEW"
        Case Else
            CheckNordicTransitCoverage43 = "OK"
    End Select
End Function

Public Function FormatSurveyorRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef2 = ""
        Exit Function
    End If
    FormatSurveyorRef2 = Trim$(CStr(v))
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function CheckNordicTransitCoverage23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitCoverage23 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicTransitCoverage23 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitCoverage23 = "REVIEW"
        Case Else
            CheckNordicTransitCoverage23 = "OK"
    End Select
End Function

