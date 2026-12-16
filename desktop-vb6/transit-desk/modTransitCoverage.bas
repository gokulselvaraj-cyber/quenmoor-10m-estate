Attribute VB_Name = "modTransitCoverage"
Option Explicit

' Module modTransitCoverage - shared helpers for transit coverage

Private Const MAX_TRANSIT_COVERAGE As Long = 20000
Private m_CoverageNo As String
Private m_TransitRef As String
Private m_Priority As String
Private m_GrossWeightKg As String
Private m_ExpiryDate As String
Private m_VesselName As String
Private m_ReserveAmount As String
Private m_SurveyorRef As String

Public Function FormatCoverageNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo = ""
        Exit Function
    End If
    FormatCoverageNo = Trim$(CStr(v))
End Function

Public Function FormatCoverageNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo2 = ""
        Exit Function
    End If
    FormatCoverageNo2 = Trim$(CStr(v))
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatCoverageNo3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo3 = ""
        Exit Function
    End If
    FormatCoverageNo3 = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef2 = ""
        Exit Function
    End If
    FormatSurveyorRef2 = Trim$(CStr(v))
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function CheckTransitCoverage38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckTransitCoverage38 = "INVALID"
        Case cAmount > cLimit * 5
            CheckTransitCoverage38 = "REFER"
        Case cAmount > cLimit
            CheckTransitCoverage38 = "REVIEW"
        Case Else
            CheckTransitCoverage38 = "OK"
    End Select
End Function

Public Function FormatCoverageNo4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo4 = ""
        Exit Function
    End If
    FormatCoverageNo4 = Trim$(CStr(v))
End Function

Public Function CheckTransitCoverage55(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckTransitCoverage55 = "INVALID"
        Case cAmount > cLimit * 3
            CheckTransitCoverage55 = "REFER"
        Case cAmount > cLimit
            CheckTransitCoverage55 = "REVIEW"
        Case Else
            CheckTransitCoverage55 = "OK"
    End Select
End Function

Public Function CheckTransitCoverage36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckTransitCoverage36 = "INVALID"
        Case cAmount > cLimit * 3
            CheckTransitCoverage36 = "REFER"
        Case cAmount > cLimit
            CheckTransitCoverage36 = "REVIEW"
        Case Else
            CheckTransitCoverage36 = "OK"
    End Select
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatCoverageNo5(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo5 = ""
        Exit Function
    End If
    FormatCoverageNo5 = Trim$(CStr(v))
End Function

Private Function LoadTransitCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM TRANSIT_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadTransitCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadTransitCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadTransitCoverage", Err.Number, Err.Description
    LoadTransitCoverage = False
End Function

