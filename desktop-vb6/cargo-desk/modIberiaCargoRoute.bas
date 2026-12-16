Attribute VB_Name = "modIberiaCargoRoute"
Option Explicit

' Module modIberiaCargoRoute - shared helpers for iberia cargo route

Private Const MAX_IBERIA_CARGO_ROUTE As Long = 20000
Private m_RouteNo As String
Private m_CargoRef As String
Private m_DeductibleAmount As String
Private m_Quantity As String
Private m_Priority As String
Private m_ReserveAmount As String
Private m_CargoClass As String
Private m_SurveyorRef As String

Private Function LoadIberiaCargoRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadIberiaCargoRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoRoute", Err.Number, Err.Description
    LoadIberiaCargoRoute = False
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Private Function LoadIberiaCargoRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadIberiaCargoRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoRoute2", Err.Number, Err.Description
    LoadIberiaCargoRoute2 = False
End Function

Public Function FormatCargoClass2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass2 = ""
        Exit Function
    End If
    FormatCargoClass2 = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function CheckIberiaCargoRoute96(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoRoute96 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaCargoRoute96 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoRoute96 = "REVIEW"
        Case Else
            CheckIberiaCargoRoute96 = "OK"
    End Select
End Function

Public Function CheckIberiaCargoRoute90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoRoute90 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaCargoRoute90 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoRoute90 = "REVIEW"
        Case Else
            CheckIberiaCargoRoute90 = "OK"
    End Select
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCargoClass3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass3 = ""
        Exit Function
    End If
    FormatCargoClass3 = Trim$(CStr(v))
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatSurveyorRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef2 = ""
        Exit Function
    End If
    FormatSurveyorRef2 = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount2 = ""
        Exit Function
    End If
    FormatReserveAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckIberiaCargoRoute29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoRoute29 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaCargoRoute29 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoRoute29 = "REVIEW"
        Case Else
            CheckIberiaCargoRoute29 = "OK"
    End Select
End Function

Private Function LoadIberiaCargoRoute3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoRoute3 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadIberiaCargoRoute3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoRoute3", Err.Number, Err.Description
    LoadIberiaCargoRoute3 = False
End Function

Public Function CheckIberiaCargoRoute21(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoRoute21 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaCargoRoute21 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoRoute21 = "REVIEW"
        Case Else
            CheckIberiaCargoRoute21 = "OK"
    End Select
End Function

Public Function CheckIberiaCargoRoute73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoRoute73 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaCargoRoute73 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoRoute73 = "REVIEW"
        Case Else
            CheckIberiaCargoRoute73 = "OK"
    End Select
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

