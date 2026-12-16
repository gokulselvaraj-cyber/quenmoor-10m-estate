Attribute VB_Name = "modAmerTransitCoverage"
Option Explicit

' Module modAmerTransitCoverage - shared helpers for amer transit coverage

Private Const MAX_AMER_TRANSIT_COVERAG As Long = 500
Private m_CoverageNo As String
Private m_TransitRef As String
Private m_ContainerCount As String
Private m_CountryCode As String
Private m_PerilCode As String
Private m_Quantity As String
Private m_TreatyRef As String
Private m_SettlementDate As String

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCoverageNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo = ""
        Exit Function
    End If
    FormatCoverageNo = Trim$(CStr(v))
End Function

Private Function LoadAmerTransitCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadAmerTransitCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitCoverage", Err.Number, Err.Description
    LoadAmerTransitCoverage = False
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatTransitRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTransitRef = ""
        Exit Function
    End If
    FormatTransitRef = Trim$(CStr(v))
End Function

Public Function FormatContainerCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount2 = ""
        Exit Function
    End If
    FormatContainerCount2 = Trim$(CStr(v))
End Function

Public Function FormatTransitRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTransitRef2 = ""
        Exit Function
    End If
    FormatTransitRef2 = Trim$(CStr(v))
End Function

Public Function CheckAmerTransitCoverage43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerTransitCoverage43 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerTransitCoverage43 = "REFER"
        Case cAmount > cLimit
            CheckAmerTransitCoverage43 = "REVIEW"
        Case Else
            CheckAmerTransitCoverage43 = "OK"
    End Select
End Function

Public Function FormatCoverageNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo2 = ""
        Exit Function
    End If
    FormatCoverageNo2 = Trim$(CStr(v))
End Function

Public Function FormatQuantity2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity2 = ""
        Exit Function
    End If
    FormatQuantity2 = Trim$(CStr(v))
End Function

Public Function CheckAmerTransitCoverage77(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerTransitCoverage77 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerTransitCoverage77 = "REFER"
        Case cAmount > cLimit
            CheckAmerTransitCoverage77 = "REVIEW"
        Case Else
            CheckAmerTransitCoverage77 = "OK"
    End Select
End Function

