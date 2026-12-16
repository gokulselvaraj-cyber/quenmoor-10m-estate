Attribute VB_Name = "modNordicCargoDepot"
Option Explicit

' Module modNordicCargoDepot - shared helpers for nordic cargo depot

Private Const MAX_NORDIC_CARGO_DEPOT As Long = 20000
Private m_DepotNo As String
Private m_CargoRef As String
Private m_BrokerRef As String
Private m_RatePct As String
Private m_Priority As String
Private m_EffectiveDate As String
Private m_PerilCode As String
Private m_Quantity As String

Public Function CheckNordicCargoDepot24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicCargoDepot24 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicCargoDepot24 = "REFER"
        Case cAmount > cLimit
            CheckNordicCargoDepot24 = "REVIEW"
        Case Else
            CheckNordicCargoDepot24 = "OK"
    End Select
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatStatusCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode2 = ""
        Exit Function
    End If
    FormatStatusCode2 = Trim$(CStr(v))
End Function

Public Function FormatPriority2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority2 = ""
        Exit Function
    End If
    FormatPriority2 = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicCargoDepot40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicCargoDepot40 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicCargoDepot40 = "REFER"
        Case cAmount > cLimit
            CheckNordicCargoDepot40 = "REVIEW"
        Case Else
            CheckNordicCargoDepot40 = "OK"
    End Select
End Function

Public Function FormatStatusCode3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode3 = ""
        Exit Function
    End If
    FormatStatusCode3 = Trim$(CStr(v))
End Function

Private Function LoadNordicCargoDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicCargoDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicCargoDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicCargoDepot", Err.Number, Err.Description
    LoadNordicCargoDepot = False
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef2 = ""
        Exit Function
    End If
    FormatBrokerRef2 = Trim$(CStr(v))
End Function

Public Function CheckNordicCargoDepot70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicCargoDepot70 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicCargoDepot70 = "REFER"
        Case cAmount > cLimit
            CheckNordicCargoDepot70 = "REVIEW"
        Case Else
            CheckNordicCargoDepot70 = "OK"
    End Select
End Function

Private Function LoadNordicCargoDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicCargoDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicCargoDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicCargoDepot2", Err.Number, Err.Description
    LoadNordicCargoDepot2 = False
End Function

Public Function CheckNordicCargoDepot25(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicCargoDepot25 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicCargoDepot25 = "REFER"
        Case cAmount > cLimit
            CheckNordicCargoDepot25 = "REVIEW"
        Case Else
            CheckNordicCargoDepot25 = "OK"
    End Select
End Function

Public Function FormatReserveAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount2 = ""
        Exit Function
    End If
    FormatReserveAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicCargoDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicCargoDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicCargoDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicCargoDepot3", Err.Number, Err.Description
    LoadNordicCargoDepot3 = False
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatTreatyRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef2 = ""
        Exit Function
    End If
    FormatTreatyRef2 = Trim$(CStr(v))
End Function

Public Function FormatCargoRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoRef = ""
        Exit Function
    End If
    FormatCargoRef = Trim$(CStr(v))
End Function

Public Function FormatPriority3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority3 = ""
        Exit Function
    End If
    FormatPriority3 = Trim$(CStr(v))
End Function

