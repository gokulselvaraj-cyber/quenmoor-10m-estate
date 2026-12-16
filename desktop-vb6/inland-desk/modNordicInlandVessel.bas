Attribute VB_Name = "modNordicInlandVessel"
Option Explicit

' Module modNordicInlandVessel - shared helpers for nordic inland vessel

Private Const MAX_NORDIC_INLAND_VESSEL As Long = 20000
Private m_VesselNo As String
Private m_InlandRef As String
Private m_SettlementDate As String
Private m_InsuredName As String
Private m_EffectiveDate As String
Private m_GrossWeightKg As String
Private m_CountryCode As String
Private m_TreatyRef As String

Public Function CheckNordicInlandVessel86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandVessel86 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandVessel86 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandVessel86 = "REVIEW"
        Case Else
            CheckNordicInlandVessel86 = "OK"
    End Select
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicInlandVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadNordicInlandVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandVessel", Err.Number, Err.Description
    LoadNordicInlandVessel = False
End Function

Public Function CheckNordicInlandVessel17(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandVessel17 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandVessel17 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandVessel17 = "REVIEW"
        Case Else
            CheckNordicInlandVessel17 = "OK"
    End Select
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckNordicInlandVessel13(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandVessel13 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandVessel13 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandVessel13 = "REVIEW"
        Case Else
            CheckNordicInlandVessel13 = "OK"
    End Select
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatTreatyRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef2 = ""
        Exit Function
    End If
    FormatTreatyRef2 = Trim$(CStr(v))
End Function

Private Function LoadNordicInlandVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadNordicInlandVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandVessel2", Err.Number, Err.Description
    LoadNordicInlandVessel2 = False
End Function

Private Function LoadNordicInlandVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadNordicInlandVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandVessel3", Err.Number, Err.Description
    LoadNordicInlandVessel3 = False
End Function

Private Function LoadNordicInlandVessel4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandVessel4 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadNordicInlandVessel4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandVessel4", Err.Number, Err.Description
    LoadNordicInlandVessel4 = False
End Function

Public Function CheckNordicInlandVessel45(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandVessel45 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandVessel45 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandVessel45 = "REVIEW"
        Case Else
            CheckNordicInlandVessel45 = "OK"
    End Select
End Function

