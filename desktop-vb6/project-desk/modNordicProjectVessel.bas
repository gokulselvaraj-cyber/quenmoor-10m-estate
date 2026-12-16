Attribute VB_Name = "modNordicProjectVessel"
Option Explicit

' Module modNordicProjectVessel - shared helpers for nordic project vessel

Private Const MAX_NORDIC_PROJECT_VESSE As Long = 5000
Private m_VesselNo As String
Private m_ProjectRef As String
Private m_CreatedTs As String
Private m_ExpiryDate As String
Private m_EffectiveDate As String
Private m_CountryCode As String
Private m_DeductibleAmount As String
Private m_LineCount As String

Private Function LoadNordicProjectVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadNordicProjectVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectVessel", Err.Number, Err.Description
    LoadNordicProjectVessel = False
End Function

Private Function LoadNordicProjectVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadNordicProjectVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectVessel2", Err.Number, Err.Description
    LoadNordicProjectVessel2 = False
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatProjectRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatProjectRef = ""
        Exit Function
    End If
    FormatProjectRef = Trim$(CStr(v))
End Function

Private Function LoadNordicProjectVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadNordicProjectVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectVessel3", Err.Number, Err.Description
    LoadNordicProjectVessel3 = False
End Function

Public Function CheckNordicProjectVessel51(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectVessel51 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicProjectVessel51 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectVessel51 = "REVIEW"
        Case Else
            CheckNordicProjectVessel51 = "OK"
    End Select
End Function

Public Function CheckNordicProjectVessel84(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectVessel84 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicProjectVessel84 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectVessel84 = "REVIEW"
        Case Else
            CheckNordicProjectVessel84 = "OK"
    End Select
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicProjectVessel4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectVessel4 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadNordicProjectVessel4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectVessel4", Err.Number, Err.Description
    LoadNordicProjectVessel4 = False
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatLineCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount2 = ""
        Exit Function
    End If
    FormatLineCount2 = Trim$(CStr(v))
End Function

Public Function FormatVesselName2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName2 = ""
        Exit Function
    End If
    FormatVesselName2 = Trim$(CStr(v))
End Function

Public Function FormatVesselNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselNo = ""
        Exit Function
    End If
    FormatVesselNo = Trim$(CStr(v))
End Function

Public Function CheckNordicProjectVessel42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectVessel42 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicProjectVessel42 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectVessel42 = "REVIEW"
        Case Else
            CheckNordicProjectVessel42 = "OK"
    End Select
End Function

