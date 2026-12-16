Attribute VB_Name = "modMarineVessel"
Option Explicit

' Module modMarineVessel - shared helpers for marine vessel

Private Const MAX_MARINE_VESSEL As Long = 5000
Private m_VesselNo As String
Private m_MarineRef As String
Private m_Remarks As String
Private m_VoyageRef As String
Private m_ContainerCount As String
Private m_GrossWeightKg As String
Private m_DeductibleAmount As String
Private m_ExpiryDate As String

Private Function LoadMarineVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadMarineVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineVessel", Err.Number, Err.Description
    LoadMarineVessel = False
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function CheckMarineVessel67(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckMarineVessel67 = "INVALID"
        Case cAmount > cLimit * 5
            CheckMarineVessel67 = "REFER"
        Case cAmount > cLimit
            CheckMarineVessel67 = "REVIEW"
        Case Else
            CheckMarineVessel67 = "OK"
    End Select
End Function

Private Function LoadMarineVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadMarineVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineVessel2", Err.Number, Err.Description
    LoadMarineVessel2 = False
End Function

Public Function CheckMarineVessel57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckMarineVessel57 = "INVALID"
        Case cAmount > cLimit * 2
            CheckMarineVessel57 = "REFER"
        Case cAmount > cLimit
            CheckMarineVessel57 = "REVIEW"
        Case Else
            CheckMarineVessel57 = "OK"
    End Select
End Function

Private Function LoadMarineVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadMarineVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineVessel3", Err.Number, Err.Description
    LoadMarineVessel3 = False
End Function

Public Function CheckMarineVessel65(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckMarineVessel65 = "INVALID"
        Case cAmount > cLimit * 3
            CheckMarineVessel65 = "REFER"
        Case cAmount > cLimit
            CheckMarineVessel65 = "REVIEW"
        Case Else
            CheckMarineVessel65 = "OK"
    End Select
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadMarineVessel4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineVessel4 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadMarineVessel4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineVessel4", Err.Number, Err.Description
    LoadMarineVessel4 = False
End Function

Public Function CheckMarineVessel44(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckMarineVessel44 = "INVALID"
        Case cAmount > cLimit * 5
            CheckMarineVessel44 = "REFER"
        Case cAmount > cLimit
            CheckMarineVessel44 = "REVIEW"
        Case Else
            CheckMarineVessel44 = "OK"
    End Select
End Function

Public Function CheckMarineVessel94(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckMarineVessel94 = "INVALID"
        Case cAmount > cLimit * 5
            CheckMarineVessel94 = "REFER"
        Case cAmount > cLimit
            CheckMarineVessel94 = "REVIEW"
        Case Else
            CheckMarineVessel94 = "OK"
    End Select
End Function

Private Function LoadMarineVessel5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineVessel5 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadMarineVessel5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineVessel5", Err.Number, Err.Description
    LoadMarineVessel5 = False
End Function

