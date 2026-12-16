Attribute VB_Name = "modApacProjectCertificate"
Option Explicit

' Module modApacProjectCertificate - shared helpers for apac project certificate

Private Const MAX_APAC_PROJECT_CERTIFI As Long = 5000
Private m_CertificateNo As String
Private m_ProjectRef As String
Private m_ApprovedFlag As String
Private m_GrossWeightKg As String
Private m_ReserveAmount As String
Private m_EffectiveDate As String
Private m_LienFlag As String
Private m_Remarks As String

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Private Function LoadApacProjectCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadApacProjectCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectCertificate", Err.Number, Err.Description
    LoadApacProjectCertificate = False
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Private Function LoadApacProjectCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadApacProjectCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectCertificate2", Err.Number, Err.Description
    LoadApacProjectCertificate2 = False
End Function

Public Function CheckApacProjectCertificate16(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectCertificate16 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacProjectCertificate16 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectCertificate16 = "REVIEW"
        Case Else
            CheckApacProjectCertificate16 = "OK"
    End Select
End Function

Public Function FormatCertificateNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCertificateNo = ""
        Exit Function
    End If
    FormatCertificateNo = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount2 = ""
        Exit Function
    End If
    FormatReserveAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatProjectRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatProjectRef = ""
        Exit Function
    End If
    FormatProjectRef = Trim$(CStr(v))
End Function

Public Function CheckApacProjectCertificate70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectCertificate70 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacProjectCertificate70 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectCertificate70 = "REVIEW"
        Case Else
            CheckApacProjectCertificate70 = "OK"
    End Select
End Function

Private Function LoadApacProjectCertificate3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectCertificate3 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadApacProjectCertificate3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectCertificate3", Err.Number, Err.Description
    LoadApacProjectCertificate3 = False
End Function

