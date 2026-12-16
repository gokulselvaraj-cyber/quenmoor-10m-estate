Attribute VB_Name = "modReinsuranceAccumulation"
Option Explicit

' Module modReinsuranceAccumulation - shared helpers for reinsurance accumulation

Private Const MAX_REINSURANCE_ACCUMULA As Long = 5000
Private m_AccumulationNo As String
Private m_ReinsuranceRef As String
Private m_CountryCode As String
Private m_TreatyRef As String
Private m_RatePct As String
Private m_Remarks As String
Private m_CreatedTs As String
Private m_PortOfLoading As String

Public Function FormatAccumulationNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatAccumulationNo = ""
        Exit Function
    End If
    FormatAccumulationNo = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatAccumulationNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatAccumulationNo2 = ""
        Exit Function
    End If
    FormatAccumulationNo2 = Trim$(CStr(v))
End Function

Public Function FormatAccumulationNo3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatAccumulationNo3 = ""
        Exit Function
    End If
    FormatAccumulationNo3 = Trim$(CStr(v))
End Function

Public Function CheckReinsuranceAccumulation77(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceAccumulation77 = "INVALID"
        Case cAmount > cLimit * 5
            CheckReinsuranceAccumulation77 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceAccumulation77 = "REVIEW"
        Case Else
            CheckReinsuranceAccumulation77 = "OK"
    End Select
End Function

Public Function CheckReinsuranceAccumulation32(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceAccumulation32 = "INVALID"
        Case cAmount > cLimit * 3
            CheckReinsuranceAccumulation32 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceAccumulation32 = "REVIEW"
        Case Else
            CheckReinsuranceAccumulation32 = "OK"
    End Select
End Function

Public Function FormatCreatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs2 = ""
        Exit Function
    End If
    FormatCreatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadReinsuranceAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadReinsuranceAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceAccumulation", Err.Number, Err.Description
    LoadReinsuranceAccumulation = False
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatAccumulationNo4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatAccumulationNo4 = ""
        Exit Function
    End If
    FormatAccumulationNo4 = Trim$(CStr(v))
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

