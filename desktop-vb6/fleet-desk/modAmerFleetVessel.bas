Attribute VB_Name = "modAmerFleetVessel"
Option Explicit

' Module modAmerFleetVessel - shared helpers for amer fleet vessel

Private Const MAX_AMER_FLEET_VESSEL As Long = 20000
Private m_VesselNo As String
Private m_FleetRef As String
Private m_CancelledFlag As String
Private m_InsuredName As String
Private m_RatePct As String
Private m_SumInsured As String
Private m_CreatedTs As String
Private m_Priority As String

Public Function CheckAmerFleetVessel41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetVessel41 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerFleetVessel41 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetVessel41 = "REVIEW"
        Case Else
            CheckAmerFleetVessel41 = "OK"
    End Select
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Private Function LoadAmerFleetVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_FLEET_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerFleetVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadAmerFleetVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerFleetVessel", Err.Number, Err.Description
    LoadAmerFleetVessel = False
End Function

Public Function CheckAmerFleetVessel49(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetVessel49 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerFleetVessel49 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetVessel49 = "REVIEW"
        Case Else
            CheckAmerFleetVessel49 = "OK"
    End Select
End Function

Public Function CheckAmerFleetVessel37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetVessel37 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerFleetVessel37 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetVessel37 = "REVIEW"
        Case Else
            CheckAmerFleetVessel37 = "OK"
    End Select
End Function

Private Function LoadAmerFleetVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_FLEET_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerFleetVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadAmerFleetVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerFleetVessel2", Err.Number, Err.Description
    LoadAmerFleetVessel2 = False
End Function

