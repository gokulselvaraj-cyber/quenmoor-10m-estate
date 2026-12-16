Attribute VB_Name = "modApacCargoAccumulation"
Option Explicit

' Module modApacCargoAccumulation - shared helpers for apac cargo accumulation

Private Const MAX_APAC_CARGO_ACCUMULAT As Long = 20000
Private m_AccumulationNo As String
Private m_CargoRef As String
Private m_ContactEmail As String
Private m_Remarks As String
Private m_CreatedTs As String
Private m_VesselName As String
Private m_CountryCode As String
Private m_RatePct As String

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function CheckApacCargoAccumulation98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoAccumulation98 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacCargoAccumulation98 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoAccumulation98 = "REVIEW"
        Case Else
            CheckApacCargoAccumulation98 = "OK"
    End Select
End Function

Public Function CheckApacCargoAccumulation86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoAccumulation86 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacCargoAccumulation86 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoAccumulation86 = "REVIEW"
        Case Else
            CheckApacCargoAccumulation86 = "OK"
    End Select
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadApacCargoAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadApacCargoAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoAccumulation", Err.Number, Err.Description
    LoadApacCargoAccumulation = False
End Function

Private Function LoadApacCargoAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadApacCargoAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoAccumulation2", Err.Number, Err.Description
    LoadApacCargoAccumulation2 = False
End Function

Private Function LoadApacCargoAccumulation3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoAccumulation3 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadApacCargoAccumulation3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoAccumulation3", Err.Number, Err.Description
    LoadApacCargoAccumulation3 = False
End Function

Public Function FormatAccumulationNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatAccumulationNo = ""
        Exit Function
    End If
    FormatAccumulationNo = Trim$(CStr(v))
End Function

Private Function LoadApacCargoAccumulation4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoAccumulation4 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadApacCargoAccumulation4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoAccumulation4", Err.Number, Err.Description
    LoadApacCargoAccumulation4 = False
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatCargoRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoRef = ""
        Exit Function
    End If
    FormatCargoRef = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatVesselName2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName2 = ""
        Exit Function
    End If
    FormatVesselName2 = Trim$(CStr(v))
End Function

Private Function LoadApacCargoAccumulation5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoAccumulation5 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadApacCargoAccumulation5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoAccumulation5", Err.Number, Err.Description
    LoadApacCargoAccumulation5 = False
End Function

Public Function CheckApacCargoAccumulation76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoAccumulation76 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacCargoAccumulation76 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoAccumulation76 = "REVIEW"
        Case Else
            CheckApacCargoAccumulation76 = "OK"
    End Select
End Function

Public Function CheckApacCargoAccumulation84(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoAccumulation84 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacCargoAccumulation84 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoAccumulation84 = "REVIEW"
        Case Else
            CheckApacCargoAccumulation84 = "OK"
    End Select
End Function

