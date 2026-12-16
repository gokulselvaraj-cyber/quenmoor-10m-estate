Attribute VB_Name = "modEmeaCargoDepot"
Option Explicit

' Module modEmeaCargoDepot - shared helpers for emea cargo depot

Private Const MAX_EMEA_CARGO_DEPOT As Long = 1000
Private m_DepotNo As String
Private m_CargoRef As String
Private m_LineCount As String
Private m_UpdatedTs As String
Private m_PortOfDischarge As String
Private m_Priority As String
Private m_DeductibleAmount As String
Private m_SettlementDate As String

Public Function CheckEmeaCargoDepot25(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaCargoDepot25 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaCargoDepot25 = "REFER"
        Case cAmount > cLimit
            CheckEmeaCargoDepot25 = "REVIEW"
        Case Else
            CheckEmeaCargoDepot25 = "OK"
    End Select
End Function

Public Function CheckEmeaCargoDepot27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaCargoDepot27 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaCargoDepot27 = "REFER"
        Case cAmount > cLimit
            CheckEmeaCargoDepot27 = "REVIEW"
        Case Else
            CheckEmeaCargoDepot27 = "OK"
    End Select
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatDepotNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDepotNo = ""
        Exit Function
    End If
    FormatDepotNo = Trim$(CStr(v))
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatCargoRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoRef = ""
        Exit Function
    End If
    FormatCargoRef = Trim$(CStr(v))
End Function

Private Function LoadEmeaCargoDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaCargoDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadEmeaCargoDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaCargoDepot", Err.Number, Err.Description
    LoadEmeaCargoDepot = False
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadEmeaCargoDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaCargoDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadEmeaCargoDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaCargoDepot2", Err.Number, Err.Description
    LoadEmeaCargoDepot2 = False
End Function

Private Function LoadEmeaCargoDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaCargoDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadEmeaCargoDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaCargoDepot3", Err.Number, Err.Description
    LoadEmeaCargoDepot3 = False
End Function

