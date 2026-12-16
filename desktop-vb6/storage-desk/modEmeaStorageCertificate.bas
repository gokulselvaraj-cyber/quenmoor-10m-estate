Attribute VB_Name = "modEmeaStorageCertificate"
Option Explicit

' Module modEmeaStorageCertificate - shared helpers for emea storage certificate

Private Const MAX_EMEA_STORAGE_CERTIFI As Long = 1000
Private m_CertificateNo As String
Private m_StorageRef As String
Private m_ReserveAmount As String
Private m_RatePct As String
Private m_ApprovedFlag As String
Private m_Quantity As String
Private m_VesselName As String
Private m_DeductibleAmount As String

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadEmeaStorageCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadEmeaStorageCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageCertificate", Err.Number, Err.Description
    LoadEmeaStorageCertificate = False
End Function

Public Function FormatStorageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef = ""
        Exit Function
    End If
    FormatStorageRef = Trim$(CStr(v))
End Function

Public Function CheckEmeaStorageCertificate42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaStorageCertificate42 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaStorageCertificate42 = "REFER"
        Case cAmount > cLimit
            CheckEmeaStorageCertificate42 = "REVIEW"
        Case Else
            CheckEmeaStorageCertificate42 = "OK"
    End Select
End Function

Public Function CheckEmeaStorageCertificate66(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaStorageCertificate66 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaStorageCertificate66 = "REFER"
        Case cAmount > cLimit
            CheckEmeaStorageCertificate66 = "REVIEW"
        Case Else
            CheckEmeaStorageCertificate66 = "OK"
    End Select
End Function

Public Function CheckEmeaStorageCertificate12(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaStorageCertificate12 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaStorageCertificate12 = "REFER"
        Case cAmount > cLimit
            CheckEmeaStorageCertificate12 = "REVIEW"
        Case Else
            CheckEmeaStorageCertificate12 = "OK"
    End Select
End Function

Private Function LoadEmeaStorageCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadEmeaStorageCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageCertificate2", Err.Number, Err.Description
    LoadEmeaStorageCertificate2 = False
End Function

Public Function FormatReserveAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount2 = ""
        Exit Function
    End If
    FormatReserveAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCertificateNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCertificateNo = ""
        Exit Function
    End If
    FormatCertificateNo = Trim$(CStr(v))
End Function

Private Function LoadEmeaStorageCertificate3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageCertificate3 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadEmeaStorageCertificate3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageCertificate3", Err.Number, Err.Description
    LoadEmeaStorageCertificate3 = False
End Function

Public Function CheckEmeaStorageCertificate40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaStorageCertificate40 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaStorageCertificate40 = "REFER"
        Case cAmount > cLimit
            CheckEmeaStorageCertificate40 = "REVIEW"
        Case Else
            CheckEmeaStorageCertificate40 = "OK"
    End Select
End Function

Private Function LoadEmeaStorageCertificate4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageCertificate4 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadEmeaStorageCertificate4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageCertificate4", Err.Number, Err.Description
    LoadEmeaStorageCertificate4 = False
End Function

