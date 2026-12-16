Attribute VB_Name = "modEmeaInlandRetrocession"
Option Explicit

' Module modEmeaInlandRetrocession - shared helpers for emea inland retrocession

Private Const MAX_EMEA_INLAND_RETROCES As Long = 20000
Private m_RetrocessionNo As String
Private m_InlandRef As String
Private m_CountryCode As String
Private m_Remarks As String
Private m_SettlementDate As String
Private m_ContainerCount As String
Private m_VesselName As String
Private m_VoyageRef As String

Private Function LoadEmeaInlandRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadEmeaInlandRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandRetrocession", Err.Number, Err.Description
    LoadEmeaInlandRetrocession = False
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadEmeaInlandRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadEmeaInlandRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandRetrocession2", Err.Number, Err.Description
    LoadEmeaInlandRetrocession2 = False
End Function

Public Function CheckEmeaInlandRetrocession13(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandRetrocession13 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaInlandRetrocession13 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandRetrocession13 = "REVIEW"
        Case Else
            CheckEmeaInlandRetrocession13 = "OK"
    End Select
End Function

Private Function LoadEmeaInlandRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadEmeaInlandRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandRetrocession3", Err.Number, Err.Description
    LoadEmeaInlandRetrocession3 = False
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

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function CheckEmeaInlandRetrocession5(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandRetrocession5 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaInlandRetrocession5 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandRetrocession5 = "REVIEW"
        Case Else
            CheckEmeaInlandRetrocession5 = "OK"
    End Select
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function CheckEmeaInlandRetrocession79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandRetrocession79 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaInlandRetrocession79 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandRetrocession79 = "REVIEW"
        Case Else
            CheckEmeaInlandRetrocession79 = "OK"
    End Select
End Function

Private Function LoadEmeaInlandRetrocession4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandRetrocession4 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadEmeaInlandRetrocession4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandRetrocession4", Err.Number, Err.Description
    LoadEmeaInlandRetrocession4 = False
End Function

