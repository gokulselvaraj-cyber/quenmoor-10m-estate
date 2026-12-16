Attribute VB_Name = "modIberiaMarineCertificate"
Option Explicit

' Module modIberiaMarineCertificate - shared helpers for iberia marine certificate

Private Const MAX_IBERIA_MARINE_CERTIF As Long = 500
Private m_CertificateNo As String
Private m_MarineRef As String
Private m_GrossAmount As String
Private m_PortOfLoading As String
Private m_RatePct As String
Private m_CurrencyCode As String
Private m_GrossWeightKg As String
Private m_Quantity As String

Private Function LoadIberiaMarineCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadIberiaMarineCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineCertificate", Err.Number, Err.Description
    LoadIberiaMarineCertificate = False
End Function

Public Function CheckIberiaMarineCertificate90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineCertificate90 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaMarineCertificate90 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineCertificate90 = "REVIEW"
        Case Else
            CheckIberiaMarineCertificate90 = "OK"
    End Select
End Function

Private Function LoadIberiaMarineCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadIberiaMarineCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineCertificate2", Err.Number, Err.Description
    LoadIberiaMarineCertificate2 = False
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

