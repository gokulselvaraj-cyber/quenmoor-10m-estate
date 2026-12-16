Attribute VB_Name = "modApacInlandCertificate"
Option Explicit

' Module modApacInlandCertificate - shared helpers for apac inland certificate

Private Const MAX_APAC_INLAND_CERTIFIC As Long = 20000
Private m_CertificateNo As String
Private m_InlandRef As String
Private m_EffectiveDate As String
Private m_LineCount As String
Private m_GrossAmount As String
Private m_CancelledFlag As String
Private m_GrossWeightKg As String
Private m_TreatyRef As String

Private Function LoadApacInlandCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadApacInlandCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandCertificate", Err.Number, Err.Description
    LoadApacInlandCertificate = False
End Function

Private Function LoadApacInlandCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadApacInlandCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandCertificate2", Err.Number, Err.Description
    LoadApacInlandCertificate2 = False
End Function

Private Function LoadApacInlandCertificate3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandCertificate3 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadApacInlandCertificate3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandCertificate3", Err.Number, Err.Description
    LoadApacInlandCertificate3 = False
End Function

Private Function LoadApacInlandCertificate4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandCertificate4 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadApacInlandCertificate4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandCertificate4", Err.Number, Err.Description
    LoadApacInlandCertificate4 = False
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadApacInlandCertificate5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandCertificate5 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadApacInlandCertificate5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandCertificate5", Err.Number, Err.Description
    LoadApacInlandCertificate5 = False
End Function

