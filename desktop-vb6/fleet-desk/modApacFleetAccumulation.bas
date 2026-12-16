Attribute VB_Name = "modApacFleetAccumulation"
Option Explicit

' Module modApacFleetAccumulation - shared helpers for apac fleet accumulation

Private Const MAX_APAC_FLEET_ACCUMULAT As Long = 5000
Private m_AccumulationNo As String
Private m_FleetRef As String
Private m_EffectiveDate As String
Private m_ContactEmail As String
Private m_PerilCode As String
Private m_BrokerRef As String
Private m_RatePct As String
Private m_Priority As String

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function CheckApacFleetAccumulation91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetAccumulation91 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacFleetAccumulation91 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetAccumulation91 = "REVIEW"
        Case Else
            CheckApacFleetAccumulation91 = "OK"
    End Select
End Function

Public Function CheckApacFleetAccumulation29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetAccumulation29 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacFleetAccumulation29 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetAccumulation29 = "REVIEW"
        Case Else
            CheckApacFleetAccumulation29 = "OK"
    End Select
End Function

Public Function CheckApacFleetAccumulation24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetAccumulation24 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacFleetAccumulation24 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetAccumulation24 = "REVIEW"
        Case Else
            CheckApacFleetAccumulation24 = "OK"
    End Select
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Private Function LoadApacFleetAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacFleetAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetAccumulation", Err.Number, Err.Description
    LoadApacFleetAccumulation = False
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function FormatContactEmail2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail2 = ""
        Exit Function
    End If
    FormatContactEmail2 = Trim$(CStr(v))
End Function

Private Function LoadApacFleetAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacFleetAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetAccumulation2", Err.Number, Err.Description
    LoadApacFleetAccumulation2 = False
End Function

Public Function CheckApacFleetAccumulation95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetAccumulation95 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacFleetAccumulation95 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetAccumulation95 = "REVIEW"
        Case Else
            CheckApacFleetAccumulation95 = "OK"
    End Select
End Function

Public Function CheckApacFleetAccumulation58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetAccumulation58 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacFleetAccumulation58 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetAccumulation58 = "REVIEW"
        Case Else
            CheckApacFleetAccumulation58 = "OK"
    End Select
End Function

Private Function LoadApacFleetAccumulation3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetAccumulation3 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacFleetAccumulation3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetAccumulation3", Err.Number, Err.Description
    LoadApacFleetAccumulation3 = False
End Function

