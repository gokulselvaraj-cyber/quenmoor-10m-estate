Attribute VB_Name = "modStorageRoute"
Option Explicit

' Module modStorageRoute - shared helpers for storage route

Private Const MAX_STORAGE_ROUTE As Long = 1000
Private m_RouteNo As String
Private m_StorageRef As String
Private m_GrossAmount As String
Private m_PortOfDischarge As String
Private m_ReserveAmount As String
Private m_BrokerRef As String
Private m_UpdatedTs As String
Private m_Remarks As String

Public Function CheckStorageRoute20(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckStorageRoute20 = "INVALID"
        Case cAmount > cLimit * 3
            CheckStorageRoute20 = "REFER"
        Case cAmount > cLimit
            CheckStorageRoute20 = "REVIEW"
        Case Else
            CheckStorageRoute20 = "OK"
    End Select
End Function

Public Function FormatRouteNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRouteNo = ""
        Exit Function
    End If
    FormatRouteNo = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatStorageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef = ""
        Exit Function
    End If
    FormatStorageRef = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckStorageRoute19(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckStorageRoute19 = "INVALID"
        Case cAmount > cLimit * 2
            CheckStorageRoute19 = "REFER"
        Case cAmount > cLimit
            CheckStorageRoute19 = "REVIEW"
        Case Else
            CheckStorageRoute19 = "OK"
    End Select
End Function

Public Function CheckStorageRoute94(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckStorageRoute94 = "INVALID"
        Case cAmount > cLimit * 5
            CheckStorageRoute94 = "REFER"
        Case cAmount > cLimit
            CheckStorageRoute94 = "REVIEW"
        Case Else
            CheckStorageRoute94 = "OK"
    End Select
End Function

Private Function LoadStorageRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM STORAGE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadStorageRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadStorageRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadStorageRoute", Err.Number, Err.Description
    LoadStorageRoute = False
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function CheckStorageRoute83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckStorageRoute83 = "INVALID"
        Case cAmount > cLimit * 2
            CheckStorageRoute83 = "REFER"
        Case cAmount > cLimit
            CheckStorageRoute83 = "REVIEW"
        Case Else
            CheckStorageRoute83 = "OK"
    End Select
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckStorageRoute61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckStorageRoute61 = "INVALID"
        Case cAmount > cLimit * 5
            CheckStorageRoute61 = "REFER"
        Case cAmount > cLimit
            CheckStorageRoute61 = "REVIEW"
        Case Else
            CheckStorageRoute61 = "OK"
    End Select
End Function

Public Function FormatStorageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef2 = ""
        Exit Function
    End If
    FormatStorageRef2 = Trim$(CStr(v))
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Private Function LoadStorageRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM STORAGE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadStorageRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadStorageRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadStorageRoute2", Err.Number, Err.Description
    LoadStorageRoute2 = False
End Function

