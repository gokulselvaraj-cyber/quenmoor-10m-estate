Attribute VB_Name = "modNordicOffshoreVessel"
Option Explicit

' Module modNordicOffshoreVessel - shared helpers for nordic offshore vessel

Private Const MAX_NORDIC_OFFSHORE_VESS As Long = 500
Private m_VesselNo As String
Private m_OffshoreRef As String
Private m_BrokerRef As String
Private m_CreatedBy As String
Private m_VesselName As String
Private m_EffectiveDate As String
Private m_InsuredName As String
Private m_ReserveAmount As String

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckNordicOffshoreVessel70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicOffshoreVessel70 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicOffshoreVessel70 = "REFER"
        Case cAmount > cLimit
            CheckNordicOffshoreVessel70 = "REVIEW"
        Case Else
            CheckNordicOffshoreVessel70 = "OK"
    End Select
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Private Function LoadNordicOffshoreVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadNordicOffshoreVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreVessel", Err.Number, Err.Description
    LoadNordicOffshoreVessel = False
End Function

Public Function CheckNordicOffshoreVessel51(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicOffshoreVessel51 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicOffshoreVessel51 = "REFER"
        Case cAmount > cLimit
            CheckNordicOffshoreVessel51 = "REVIEW"
        Case Else
            CheckNordicOffshoreVessel51 = "OK"
    End Select
End Function

Private Function LoadNordicOffshoreVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadNordicOffshoreVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreVessel2", Err.Number, Err.Description
    LoadNordicOffshoreVessel2 = False
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function FormatOffshoreRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef = ""
        Exit Function
    End If
    FormatOffshoreRef = Trim$(CStr(v))
End Function

Public Function FormatCreatedBy2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy2 = ""
        Exit Function
    End If
    FormatCreatedBy2 = Trim$(CStr(v))
End Function

Private Function LoadNordicOffshoreVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadNordicOffshoreVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreVessel3", Err.Number, Err.Description
    LoadNordicOffshoreVessel3 = False
End Function

Public Function FormatCargoClass2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass2 = ""
        Exit Function
    End If
    FormatCargoClass2 = Trim$(CStr(v))
End Function

Private Function LoadNordicOffshoreVessel4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreVessel4 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadNordicOffshoreVessel4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreVessel4", Err.Number, Err.Description
    LoadNordicOffshoreVessel4 = False
End Function

