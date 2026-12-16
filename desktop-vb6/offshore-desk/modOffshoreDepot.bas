Attribute VB_Name = "modOffshoreDepot"
Option Explicit

' Module modOffshoreDepot - shared helpers for offshore depot

Private Const MAX_OFFSHORE_DEPOT As Long = 1000
Private m_DepotNo As String
Private m_OffshoreRef As String
Private m_SettlementDate As String
Private m_RatePct As String
Private m_Quantity As String
Private m_PortOfLoading As String
Private m_PerilCode As String
Private m_StatusCode As String

Public Function FormatOffshoreRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef = ""
        Exit Function
    End If
    FormatOffshoreRef = Trim$(CStr(v))
End Function

Public Function FormatOffshoreRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef2 = ""
        Exit Function
    End If
    FormatOffshoreRef2 = Trim$(CStr(v))
End Function

Public Function CheckOffshoreDepot73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreDepot73 = "INVALID"
        Case cAmount > cLimit * 2
            CheckOffshoreDepot73 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreDepot73 = "REVIEW"
        Case Else
            CheckOffshoreDepot73 = "OK"
    End Select
End Function

Public Function CheckOffshoreDepot68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreDepot68 = "INVALID"
        Case cAmount > cLimit * 5
            CheckOffshoreDepot68 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreDepot68 = "REVIEW"
        Case Else
            CheckOffshoreDepot68 = "OK"
    End Select
End Function

Private Function LoadOffshoreDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM OFFSHORE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadOffshoreDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadOffshoreDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadOffshoreDepot", Err.Number, Err.Description
    LoadOffshoreDepot = False
End Function

Private Function LoadOffshoreDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM OFFSHORE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadOffshoreDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadOffshoreDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadOffshoreDepot2", Err.Number, Err.Description
    LoadOffshoreDepot2 = False
End Function

Private Function LoadOffshoreDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM OFFSHORE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadOffshoreDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadOffshoreDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadOffshoreDepot3", Err.Number, Err.Description
    LoadOffshoreDepot3 = False
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatDepotNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDepotNo = ""
        Exit Function
    End If
    FormatDepotNo = Trim$(CStr(v))
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Public Function FormatCargoClass2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass2 = ""
        Exit Function
    End If
    FormatCargoClass2 = Trim$(CStr(v))
End Function

Public Function CheckOffshoreDepot18(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreDepot18 = "INVALID"
        Case cAmount > cLimit * 5
            CheckOffshoreDepot18 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreDepot18 = "REVIEW"
        Case Else
            CheckOffshoreDepot18 = "OK"
    End Select
End Function

