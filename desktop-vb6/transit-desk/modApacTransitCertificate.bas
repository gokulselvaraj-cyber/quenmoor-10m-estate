Attribute VB_Name = "modApacTransitCertificate"
Option Explicit

' Module modApacTransitCertificate - shared helpers for apac transit certificate

Private Const MAX_APAC_TRANSIT_CERTIFI As Long = 5000
Private m_CertificateNo As String
Private m_TransitRef As String
Private m_ApprovedFlag As String
Private m_StatusCode As String
Private m_Quantity As String
Private m_CreatedTs As String
Private m_InsuredName As String
Private m_LienFlag As String

Public Function FormatCertificateNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCertificateNo = ""
        Exit Function
    End If
    FormatCertificateNo = Trim$(CStr(v))
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function CheckApacTransitCertificate33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitCertificate33 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacTransitCertificate33 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitCertificate33 = "REVIEW"
        Case Else
            CheckApacTransitCertificate33 = "OK"
    End Select
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function CheckApacTransitCertificate58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitCertificate58 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacTransitCertificate58 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitCertificate58 = "REVIEW"
        Case Else
            CheckApacTransitCertificate58 = "OK"
    End Select
End Function

Private Function LoadApacTransitCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_TRANSIT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacTransitCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadApacTransitCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacTransitCertificate", Err.Number, Err.Description
    LoadApacTransitCertificate = False
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatPriority2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority2 = ""
        Exit Function
    End If
    FormatPriority2 = Trim$(CStr(v))
End Function

Public Function CheckApacTransitCertificate11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitCertificate11 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacTransitCertificate11 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitCertificate11 = "REVIEW"
        Case Else
            CheckApacTransitCertificate11 = "OK"
    End Select
End Function

Private Function LoadApacTransitCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_TRANSIT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacTransitCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadApacTransitCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacTransitCertificate2", Err.Number, Err.Description
    LoadApacTransitCertificate2 = False
End Function

