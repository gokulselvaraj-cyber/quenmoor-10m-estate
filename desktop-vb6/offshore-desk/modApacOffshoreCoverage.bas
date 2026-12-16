Attribute VB_Name = "modApacOffshoreCoverage"
Option Explicit

' Module modApacOffshoreCoverage - shared helpers for apac offshore coverage

Private Const MAX_APAC_OFFSHORE_COVERA As Long = 5000
Private m_CoverageNo As String
Private m_OffshoreRef As String
Private m_Remarks As String
Private m_PerilCode As String
Private m_VesselName As String
Private m_NetAmount As String
Private m_ApprovedFlag As String
Private m_VoyageRef As String

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function FormatDeductibleAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount2 = ""
        Exit Function
    End If
    FormatDeductibleAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckApacOffshoreCoverage43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreCoverage43 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacOffshoreCoverage43 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreCoverage43 = "REVIEW"
        Case Else
            CheckApacOffshoreCoverage43 = "OK"
    End Select
End Function

Public Function CheckApacOffshoreCoverage86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreCoverage86 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacOffshoreCoverage86 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreCoverage86 = "REVIEW"
        Case Else
            CheckApacOffshoreCoverage86 = "OK"
    End Select
End Function

Private Function LoadApacOffshoreCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadApacOffshoreCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreCoverage", Err.Number, Err.Description
    LoadApacOffshoreCoverage = False
End Function

