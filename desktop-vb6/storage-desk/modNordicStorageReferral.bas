Attribute VB_Name = "modNordicStorageReferral"
Option Explicit

' Module modNordicStorageReferral - shared helpers for nordic storage referral

Private Const MAX_NORDIC_STORAGE_REFER As Long = 500
Private m_ReferralNo As String
Private m_StorageRef As String
Private m_CreatedTs As String
Private m_VoyageRef As String
Private m_RatePct As String
Private m_TreatyRef As String
Private m_PerilCode As String
Private m_VesselName As String

Private Function LoadNordicStorageReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadNordicStorageReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageReferral", Err.Number, Err.Description
    LoadNordicStorageReferral = False
End Function

Private Function LoadNordicStorageReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadNordicStorageReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageReferral2", Err.Number, Err.Description
    LoadNordicStorageReferral2 = False
End Function

Public Function CheckNordicStorageReferral58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageReferral58 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicStorageReferral58 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageReferral58 = "REVIEW"
        Case Else
            CheckNordicStorageReferral58 = "OK"
    End Select
End Function

Public Function CheckNordicStorageReferral11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageReferral11 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicStorageReferral11 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageReferral11 = "REVIEW"
        Case Else
            CheckNordicStorageReferral11 = "OK"
    End Select
End Function

Private Function LoadNordicStorageReferral3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageReferral3 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadNordicStorageReferral3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageReferral3", Err.Number, Err.Description
    LoadNordicStorageReferral3 = False
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckNordicStorageReferral22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageReferral22 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicStorageReferral22 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageReferral22 = "REVIEW"
        Case Else
            CheckNordicStorageReferral22 = "OK"
    End Select
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckNordicStorageReferral7(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageReferral7 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicStorageReferral7 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageReferral7 = "REVIEW"
        Case Else
            CheckNordicStorageReferral7 = "OK"
    End Select
End Function

Public Function CheckNordicStorageReferral39(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageReferral39 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicStorageReferral39 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageReferral39 = "REVIEW"
        Case Else
            CheckNordicStorageReferral39 = "OK"
    End Select
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function CheckNordicStorageReferral38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageReferral38 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicStorageReferral38 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageReferral38 = "REVIEW"
        Case Else
            CheckNordicStorageReferral38 = "OK"
    End Select
End Function

