Attribute VB_Name = "modEmeaInlandVessel"
Option Explicit

' Module modEmeaInlandVessel - shared helpers for emea inland vessel

Private Const MAX_EMEA_INLAND_VESSEL As Long = 20000
Private m_VesselNo As String
Private m_InlandRef As String
Private m_DeductibleAmount As String
Private m_VoyageRef As String
Private m_InsuredName As String
Private m_TaxAmount As String
Private m_RatePct As String
Private m_ExpiryDate As String

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Private Function LoadEmeaInlandVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadEmeaInlandVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandVessel", Err.Number, Err.Description
    LoadEmeaInlandVessel = False
End Function

Private Function LoadEmeaInlandVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadEmeaInlandVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandVessel2", Err.Number, Err.Description
    LoadEmeaInlandVessel2 = False
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckEmeaInlandVessel22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandVessel22 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaInlandVessel22 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandVessel22 = "REVIEW"
        Case Else
            CheckEmeaInlandVessel22 = "OK"
    End Select
End Function

Private Function LoadEmeaInlandVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadEmeaInlandVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandVessel3", Err.Number, Err.Description
    LoadEmeaInlandVessel3 = False
End Function

Public Function FormatVoyageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef2 = ""
        Exit Function
    End If
    FormatVoyageRef2 = Trim$(CStr(v))
End Function

Public Function CheckEmeaInlandVessel44(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandVessel44 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaInlandVessel44 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandVessel44 = "REVIEW"
        Case Else
            CheckEmeaInlandVessel44 = "OK"
    End Select
End Function

