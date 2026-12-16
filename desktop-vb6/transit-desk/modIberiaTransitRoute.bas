Attribute VB_Name = "modIberiaTransitRoute"
Option Explicit

' Module modIberiaTransitRoute - shared helpers for iberia transit route

Private Const MAX_IBERIA_TRANSIT_ROUTE As Long = 5000
Private m_RouteNo As String
Private m_TransitRef As String
Private m_ExpiryDate As String
Private m_CreatedBy As String
Private m_EffectiveDate As String
Private m_TreatyRef As String
Private m_LineCount As String
Private m_SurveyorRef As String

Public Function CheckIberiaTransitRoute39(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaTransitRoute39 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaTransitRoute39 = "REFER"
        Case cAmount > cLimit
            CheckIberiaTransitRoute39 = "REVIEW"
        Case Else
            CheckIberiaTransitRoute39 = "OK"
    End Select
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadIberiaTransitRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_TRANSIT_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaTransitRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadIberiaTransitRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaTransitRoute", Err.Number, Err.Description
    LoadIberiaTransitRoute = False
End Function

Public Function CheckIberiaTransitRoute95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaTransitRoute95 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaTransitRoute95 = "REFER"
        Case cAmount > cLimit
            CheckIberiaTransitRoute95 = "REVIEW"
        Case Else
            CheckIberiaTransitRoute95 = "OK"
    End Select
End Function

Public Function FormatTransitRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTransitRef = ""
        Exit Function
    End If
    FormatTransitRef = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatTransitRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTransitRef2 = ""
        Exit Function
    End If
    FormatTransitRef2 = Trim$(CStr(v))
End Function

Public Function FormatTransitRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTransitRef3 = ""
        Exit Function
    End If
    FormatTransitRef3 = Trim$(CStr(v))
End Function

Public Function FormatRouteNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRouteNo = ""
        Exit Function
    End If
    FormatRouteNo = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs2 = ""
        Exit Function
    End If
    FormatUpdatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadIberiaTransitRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_TRANSIT_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaTransitRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadIberiaTransitRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaTransitRoute2", Err.Number, Err.Description
    LoadIberiaTransitRoute2 = False
End Function

