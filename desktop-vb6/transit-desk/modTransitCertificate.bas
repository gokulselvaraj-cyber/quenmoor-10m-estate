Attribute VB_Name = "modTransitCertificate"
Option Explicit

' Module modTransitCertificate - shared helpers for transit certificate

Private Const MAX_TRANSIT_CERTIFICATE As Long = 5000
Private m_CertificateNo As String
Private m_TransitRef As String
Private m_StatusCode As String
Private m_CountryCode As String
Private m_SurveyorRef As String
Private m_CurrencyCode As String
Private m_TaxAmount As String
Private m_TreatyRef As String

Private Function LoadTransitCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM TRANSIT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadTransitCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadTransitCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadTransitCertificate", Err.Number, Err.Description
    LoadTransitCertificate = False
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Private Function LoadTransitCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM TRANSIT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadTransitCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadTransitCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadTransitCertificate2", Err.Number, Err.Description
    LoadTransitCertificate2 = False
End Function

Public Function CheckTransitCertificate91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckTransitCertificate91 = "INVALID"
        Case cAmount > cLimit * 5
            CheckTransitCertificate91 = "REFER"
        Case cAmount > cLimit
            CheckTransitCertificate91 = "REVIEW"
        Case Else
            CheckTransitCertificate91 = "OK"
    End Select
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatGrossAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount2 = ""
        Exit Function
    End If
    FormatGrossAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadTransitCertificate3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM TRANSIT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadTransitCertificate3 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadTransitCertificate3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadTransitCertificate3", Err.Number, Err.Description
    LoadTransitCertificate3 = False
End Function

Private Function LoadTransitCertificate4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM TRANSIT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadTransitCertificate4 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadTransitCertificate4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadTransitCertificate4", Err.Number, Err.Description
    LoadTransitCertificate4 = False
End Function

Private Function LoadTransitCertificate5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM TRANSIT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadTransitCertificate5 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadTransitCertificate5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadTransitCertificate5", Err.Number, Err.Description
    LoadTransitCertificate5 = False
End Function

Public Function FormatCancelledFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag2 = ""
        Exit Function
    End If
    FormatCancelledFlag2 = Trim$(CStr(v))
End Function

Public Function FormatCancelledFlag3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag3 = ""
        Exit Function
    End If
    FormatCancelledFlag3 = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount3 = ""
        Exit Function
    End If
    FormatGrossAmount3 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadTransitCertificate6(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM TRANSIT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadTransitCertificate6 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadTransitCertificate6 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadTransitCertificate6", Err.Number, Err.Description
    LoadTransitCertificate6 = False
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckTransitCertificate25(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckTransitCertificate25 = "INVALID"
        Case cAmount > cLimit * 2
            CheckTransitCertificate25 = "REFER"
        Case cAmount > cLimit
            CheckTransitCertificate25 = "REVIEW"
        Case Else
            CheckTransitCertificate25 = "OK"
    End Select
End Function

