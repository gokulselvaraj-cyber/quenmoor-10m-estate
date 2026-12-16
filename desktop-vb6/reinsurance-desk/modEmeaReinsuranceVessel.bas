Attribute VB_Name = "modEmeaReinsuranceVessel"
Option Explicit

' Module modEmeaReinsuranceVessel - shared helpers for emea reinsurance vessel

Private Const MAX_EMEA_REINSURANCE_VES As Long = 20000
Private m_VesselNo As String
Private m_ReinsuranceRef As String
Private m_CargoClass As String
Private m_RatePct As String
Private m_BrokerRef As String
Private m_PerilCode As String
Private m_NetAmount As String
Private m_StatusCode As String

Public Function CheckEmeaReinsuranceVessel57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsuranceVessel57 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaReinsuranceVessel57 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsuranceVessel57 = "REVIEW"
        Case Else
            CheckEmeaReinsuranceVessel57 = "OK"
    End Select
End Function

Private Function LoadEmeaReinsuranceVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_REINSURANCE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaReinsuranceVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadEmeaReinsuranceVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaReinsuranceVessel", Err.Number, Err.Description
    LoadEmeaReinsuranceVessel = False
End Function

Private Function LoadEmeaReinsuranceVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_REINSURANCE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaReinsuranceVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadEmeaReinsuranceVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaReinsuranceVessel2", Err.Number, Err.Description
    LoadEmeaReinsuranceVessel2 = False
End Function

Public Function CheckEmeaReinsuranceVessel54(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsuranceVessel54 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaReinsuranceVessel54 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsuranceVessel54 = "REVIEW"
        Case Else
            CheckEmeaReinsuranceVessel54 = "OK"
    End Select
End Function

Public Function CheckEmeaReinsuranceVessel69(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsuranceVessel69 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaReinsuranceVessel69 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsuranceVessel69 = "REVIEW"
        Case Else
            CheckEmeaReinsuranceVessel69 = "OK"
    End Select
End Function

Private Function LoadEmeaReinsuranceVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_REINSURANCE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaReinsuranceVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadEmeaReinsuranceVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaReinsuranceVessel3", Err.Number, Err.Description
    LoadEmeaReinsuranceVessel3 = False
End Function

Public Function CheckEmeaReinsuranceVessel99(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsuranceVessel99 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaReinsuranceVessel99 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsuranceVessel99 = "REVIEW"
        Case Else
            CheckEmeaReinsuranceVessel99 = "OK"
    End Select
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function CheckEmeaReinsuranceVessel34(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsuranceVessel34 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaReinsuranceVessel34 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsuranceVessel34 = "REVIEW"
        Case Else
            CheckEmeaReinsuranceVessel34 = "OK"
    End Select
End Function

