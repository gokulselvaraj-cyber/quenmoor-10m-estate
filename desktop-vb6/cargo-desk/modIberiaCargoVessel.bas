Attribute VB_Name = "modIberiaCargoVessel"
Option Explicit

' Module modIberiaCargoVessel - shared helpers for iberia cargo vessel

Private Const MAX_IBERIA_CARGO_VESSEL As Long = 500
Private m_VesselNo As String
Private m_CargoRef As String
Private m_CancelledFlag As String
Private m_SumInsured As String
Private m_CurrencyCode As String
Private m_PortOfDischarge As String
Private m_Quantity As String
Private m_RatePct As String

Public Function CheckIberiaCargoVessel62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoVessel62 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaCargoVessel62 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoVessel62 = "REVIEW"
        Case Else
            CheckIberiaCargoVessel62 = "OK"
    End Select
End Function

Private Function LoadIberiaCargoVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadIberiaCargoVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoVessel", Err.Number, Err.Description
    LoadIberiaCargoVessel = False
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatSumInsured2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured2 = ""
        Exit Function
    End If
    FormatSumInsured2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatVesselNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselNo = ""
        Exit Function
    End If
    FormatVesselNo = Trim$(CStr(v))
End Function

Public Function CheckIberiaCargoVessel69(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoVessel69 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaCargoVessel69 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoVessel69 = "REVIEW"
        Case Else
            CheckIberiaCargoVessel69 = "OK"
    End Select
End Function

Private Function LoadIberiaCargoVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadIberiaCargoVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoVessel2", Err.Number, Err.Description
    LoadIberiaCargoVessel2 = False
End Function

Private Function LoadIberiaCargoVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadIberiaCargoVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoVessel3", Err.Number, Err.Description
    LoadIberiaCargoVessel3 = False
End Function

Private Function LoadIberiaCargoVessel4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoVessel4 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadIberiaCargoVessel4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoVessel4", Err.Number, Err.Description
    LoadIberiaCargoVessel4 = False
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckIberiaCargoVessel54(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoVessel54 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaCargoVessel54 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoVessel54 = "REVIEW"
        Case Else
            CheckIberiaCargoVessel54 = "OK"
    End Select
End Function

