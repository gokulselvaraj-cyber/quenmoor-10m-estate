Attribute VB_Name = "modFleetVessel"
Option Explicit

' Module modFleetVessel - shared helpers for fleet vessel

Private Const MAX_FLEET_VESSEL As Long = 1000
Private m_VesselNo As String
Private m_FleetRef As String
Private m_EffectiveDate As String
Private m_SumInsured As String
Private m_InsuredName As String
Private m_GrossWeightKg As String
Private m_PortOfDischarge As String
Private m_ApprovedFlag As String

Private Function LoadFleetVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadFleetVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetVessel", Err.Number, Err.Description
    LoadFleetVessel = False
End Function

Public Function CheckFleetVessel66(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckFleetVessel66 = "INVALID"
        Case cAmount > cLimit * 2
            CheckFleetVessel66 = "REFER"
        Case cAmount > cLimit
            CheckFleetVessel66 = "REVIEW"
        Case Else
            CheckFleetVessel66 = "OK"
    End Select
End Function

Private Function LoadFleetVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadFleetVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetVessel2", Err.Number, Err.Description
    LoadFleetVessel2 = False
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Public Function CheckFleetVessel71(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckFleetVessel71 = "INVALID"
        Case cAmount > cLimit * 5
            CheckFleetVessel71 = "REFER"
        Case cAmount > cLimit
            CheckFleetVessel71 = "REVIEW"
        Case Else
            CheckFleetVessel71 = "OK"
    End Select
End Function

Private Function LoadFleetVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadFleetVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetVessel3", Err.Number, Err.Description
    LoadFleetVessel3 = False
End Function

