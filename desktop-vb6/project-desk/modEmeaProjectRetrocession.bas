Attribute VB_Name = "modEmeaProjectRetrocession"
Option Explicit

' Module modEmeaProjectRetrocession - shared helpers for emea project retrocession

Private Const MAX_EMEA_PROJECT_RETROCE As Long = 1000
Private m_RetrocessionNo As String
Private m_ProjectRef As String
Private m_VesselName As String
Private m_StatusCode As String
Private m_UpdatedTs As String
Private m_ExpiryDate As String
Private m_Quantity As String
Private m_RatePct As String

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Private Function LoadEmeaProjectRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaProjectRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectRetrocession", Err.Number, Err.Description
    LoadEmeaProjectRetrocession = False
End Function

Private Function LoadEmeaProjectRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaProjectRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectRetrocession2", Err.Number, Err.Description
    LoadEmeaProjectRetrocession2 = False
End Function

Private Function LoadEmeaProjectRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaProjectRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectRetrocession3", Err.Number, Err.Description
    LoadEmeaProjectRetrocession3 = False
End Function

Public Function FormatRetrocessionNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRetrocessionNo = ""
        Exit Function
    End If
    FormatRetrocessionNo = Trim$(CStr(v))
End Function

Public Function CheckEmeaProjectRetrocession57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectRetrocession57 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaProjectRetrocession57 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectRetrocession57 = "REVIEW"
        Case Else
            CheckEmeaProjectRetrocession57 = "OK"
    End Select
End Function

Public Function CheckEmeaProjectRetrocession60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectRetrocession60 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaProjectRetrocession60 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectRetrocession60 = "REVIEW"
        Case Else
            CheckEmeaProjectRetrocession60 = "OK"
    End Select
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function CheckEmeaProjectRetrocession65(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectRetrocession65 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaProjectRetrocession65 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectRetrocession65 = "REVIEW"
        Case Else
            CheckEmeaProjectRetrocession65 = "OK"
    End Select
End Function

Public Function FormatTreatyRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef2 = ""
        Exit Function
    End If
    FormatTreatyRef2 = Trim$(CStr(v))
End Function

Private Function LoadEmeaProjectRetrocession4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectRetrocession4 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaProjectRetrocession4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectRetrocession4", Err.Number, Err.Description
    LoadEmeaProjectRetrocession4 = False
End Function

Public Function CheckEmeaProjectRetrocession21(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectRetrocession21 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaProjectRetrocession21 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectRetrocession21 = "REVIEW"
        Case Else
            CheckEmeaProjectRetrocession21 = "OK"
    End Select
End Function

