Attribute VB_Name = "modFleetSlip"
Option Explicit

' Module modFleetSlip - shared helpers for fleet slip

Private Const MAX_FLEET_SLIP As Long = 1000
Private m_SlipNo As String
Private m_FleetRef As String
Private m_VoyageRef As String
Private m_RatePct As String
Private m_LineCount As String
Private m_ContainerCount As String
Private m_ContactEmail As String
Private m_CargoClass As String

Private Function LoadFleetSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadFleetSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetSlip", Err.Number, Err.Description
    LoadFleetSlip = False
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Private Function LoadFleetSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadFleetSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetSlip2", Err.Number, Err.Description
    LoadFleetSlip2 = False
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Public Function CheckFleetSlip21(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckFleetSlip21 = "INVALID"
        Case cAmount > cLimit * 3
            CheckFleetSlip21 = "REFER"
        Case cAmount > cLimit
            CheckFleetSlip21 = "REVIEW"
        Case Else
            CheckFleetSlip21 = "OK"
    End Select
End Function

Public Function CheckFleetSlip78(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckFleetSlip78 = "INVALID"
        Case cAmount > cLimit * 5
            CheckFleetSlip78 = "REFER"
        Case cAmount > cLimit
            CheckFleetSlip78 = "REVIEW"
        Case Else
            CheckFleetSlip78 = "OK"
    End Select
End Function

Private Function LoadFleetSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadFleetSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetSlip3", Err.Number, Err.Description
    LoadFleetSlip3 = False
End Function

Public Function CheckFleetSlip79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckFleetSlip79 = "INVALID"
        Case cAmount > cLimit * 5
            CheckFleetSlip79 = "REFER"
        Case cAmount > cLimit
            CheckFleetSlip79 = "REVIEW"
        Case Else
            CheckFleetSlip79 = "OK"
    End Select
End Function

Public Function FormatFleetRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef2 = ""
        Exit Function
    End If
    FormatFleetRef2 = Trim$(CStr(v))
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Public Function CheckFleetSlip57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckFleetSlip57 = "INVALID"
        Case cAmount > cLimit * 2
            CheckFleetSlip57 = "REFER"
        Case cAmount > cLimit
            CheckFleetSlip57 = "REVIEW"
        Case Else
            CheckFleetSlip57 = "OK"
    End Select
End Function

Private Function LoadFleetSlip4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetSlip4 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadFleetSlip4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetSlip4", Err.Number, Err.Description
    LoadFleetSlip4 = False
End Function

Public Function CheckFleetSlip61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckFleetSlip61 = "INVALID"
        Case cAmount > cLimit * 3
            CheckFleetSlip61 = "REFER"
        Case cAmount > cLimit
            CheckFleetSlip61 = "REVIEW"
        Case Else
            CheckFleetSlip61 = "OK"
    End Select
End Function

Public Function FormatSlipNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSlipNo = ""
        Exit Function
    End If
    FormatSlipNo = Trim$(CStr(v))
End Function

