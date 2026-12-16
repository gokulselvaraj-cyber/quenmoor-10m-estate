Attribute VB_Name = "modApacHullCoverage"
Option Explicit

' Module modApacHullCoverage - shared helpers for apac hull coverage

Private Const MAX_APAC_HULL_COVERAGE As Long = 20000
Private m_CoverageNo As String
Private m_HullRef As String
Private m_ContactEmail As String
Private m_InsuredName As String
Private m_ContainerCount As String
Private m_CreatedBy As String
Private m_ExpiryDate As String
Private m_LineCount As String

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function FormatCancelledFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag2 = ""
        Exit Function
    End If
    FormatCancelledFlag2 = Trim$(CStr(v))
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatHullRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef2 = ""
        Exit Function
    End If
    FormatHullRef2 = Trim$(CStr(v))
End Function

Private Function LoadApacHullCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadApacHullCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullCoverage", Err.Number, Err.Description
    LoadApacHullCoverage = False
End Function

Public Function FormatCoverageNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo = ""
        Exit Function
    End If
    FormatCoverageNo = Trim$(CStr(v))
End Function

Public Function FormatHullRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef3 = ""
        Exit Function
    End If
    FormatHullRef3 = Trim$(CStr(v))
End Function

Public Function FormatCoverageNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo2 = ""
        Exit Function
    End If
    FormatCoverageNo2 = Trim$(CStr(v))
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function CheckApacHullCoverage25(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacHullCoverage25 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacHullCoverage25 = "REFER"
        Case cAmount > cLimit
            CheckApacHullCoverage25 = "REVIEW"
        Case Else
            CheckApacHullCoverage25 = "OK"
    End Select
End Function

