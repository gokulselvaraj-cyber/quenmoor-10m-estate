Attribute VB_Name = "modAmerMarineCertificate"
Option Explicit

' Module modAmerMarineCertificate - shared helpers for amer marine certificate

Private Const MAX_AMER_MARINE_CERTIFIC As Long = 20000
Private m_CertificateNo As String
Private m_MarineRef As String
Private m_CreatedTs As String
Private m_EffectiveDate As String
Private m_VesselName As String
Private m_LineCount As String
Private m_PortOfLoading As String
Private m_CancelledFlag As String

Private Function LoadAmerMarineCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerMarineCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineCertificate", Err.Number, Err.Description
    LoadAmerMarineCertificate = False
End Function

Public Function CheckAmerMarineCertificate33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineCertificate33 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerMarineCertificate33 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineCertificate33 = "REVIEW"
        Case Else
            CheckAmerMarineCertificate33 = "OK"
    End Select
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function CheckAmerMarineCertificate35(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineCertificate35 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerMarineCertificate35 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineCertificate35 = "REVIEW"
        Case Else
            CheckAmerMarineCertificate35 = "OK"
    End Select
End Function

Private Function LoadAmerMarineCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerMarineCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineCertificate2", Err.Number, Err.Description
    LoadAmerMarineCertificate2 = False
End Function

Public Function CheckAmerMarineCertificate86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineCertificate86 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerMarineCertificate86 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineCertificate86 = "REVIEW"
        Case Else
            CheckAmerMarineCertificate86 = "OK"
    End Select
End Function

Public Function FormatLineCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount2 = ""
        Exit Function
    End If
    FormatLineCount2 = Trim$(CStr(v))
End Function

Private Function LoadAmerMarineCertificate3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineCertificate3 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerMarineCertificate3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineCertificate3", Err.Number, Err.Description
    LoadAmerMarineCertificate3 = False
End Function

Public Function FormatVesselName2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName2 = ""
        Exit Function
    End If
    FormatVesselName2 = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCertificateNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCertificateNo = ""
        Exit Function
    End If
    FormatCertificateNo = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadAmerMarineCertificate4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineCertificate4 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerMarineCertificate4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineCertificate4", Err.Number, Err.Description
    LoadAmerMarineCertificate4 = False
End Function

Public Function CheckAmerMarineCertificate56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineCertificate56 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerMarineCertificate56 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineCertificate56 = "REVIEW"
        Case Else
            CheckAmerMarineCertificate56 = "OK"
    End Select
End Function

