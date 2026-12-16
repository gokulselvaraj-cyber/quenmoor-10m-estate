Attribute VB_Name = "modAmerOffshoreRetrocession"
Option Explicit

' Module modAmerOffshoreRetrocession - shared helpers for amer offshore retrocession

Private Const MAX_AMER_OFFSHORE_RETROC As Long = 5000
Private m_RetrocessionNo As String
Private m_OffshoreRef As String
Private m_VoyageRef As String
Private m_ContactEmail As String
Private m_VesselName As String
Private m_GrossWeightKg As String
Private m_StatusCode As String
Private m_CurrencyCode As String

Public Function CheckAmerOffshoreRetrocession81(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreRetrocession81 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerOffshoreRetrocession81 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreRetrocession81 = "REVIEW"
        Case Else
            CheckAmerOffshoreRetrocession81 = "OK"
    End Select
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatSettlementDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate2 = ""
        Exit Function
    End If
    FormatSettlementDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Private Function LoadAmerOffshoreRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadAmerOffshoreRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreRetrocession", Err.Number, Err.Description
    LoadAmerOffshoreRetrocession = False
End Function

Public Function FormatVoyageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef2 = ""
        Exit Function
    End If
    FormatVoyageRef2 = Trim$(CStr(v))
End Function

Public Function CheckAmerOffshoreRetrocession87(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreRetrocession87 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerOffshoreRetrocession87 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreRetrocession87 = "REVIEW"
        Case Else
            CheckAmerOffshoreRetrocession87 = "OK"
    End Select
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Private Function LoadAmerOffshoreRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadAmerOffshoreRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreRetrocession2", Err.Number, Err.Description
    LoadAmerOffshoreRetrocession2 = False
End Function

Public Function CheckAmerOffshoreRetrocession42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreRetrocession42 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerOffshoreRetrocession42 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreRetrocession42 = "REVIEW"
        Case Else
            CheckAmerOffshoreRetrocession42 = "OK"
    End Select
End Function

Private Function LoadAmerOffshoreRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadAmerOffshoreRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreRetrocession3", Err.Number, Err.Description
    LoadAmerOffshoreRetrocession3 = False
End Function

