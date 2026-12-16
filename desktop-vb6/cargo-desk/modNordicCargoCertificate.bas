Attribute VB_Name = "modNordicCargoCertificate"
Option Explicit

' Module modNordicCargoCertificate - shared helpers for nordic cargo certificate

Private Const MAX_NORDIC_CARGO_CERTIFI As Long = 20000
Private m_CertificateNo As String
Private m_CargoRef As String
Private m_VesselName As String
Private m_SurveyorRef As String
Private m_PortOfLoading As String
Private m_SettlementDate As String
Private m_NetAmount As String
Private m_ApprovedFlag As String

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function CheckNordicCargoCertificate42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicCargoCertificate42 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicCargoCertificate42 = "REFER"
        Case cAmount > cLimit
            CheckNordicCargoCertificate42 = "REVIEW"
        Case Else
            CheckNordicCargoCertificate42 = "OK"
    End Select
End Function

Public Function CheckNordicCargoCertificate27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicCargoCertificate27 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicCargoCertificate27 = "REFER"
        Case cAmount > cLimit
            CheckNordicCargoCertificate27 = "REVIEW"
        Case Else
            CheckNordicCargoCertificate27 = "OK"
    End Select
End Function

Private Function LoadNordicCargoCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_CARGO_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicCargoCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadNordicCargoCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicCargoCertificate", Err.Number, Err.Description
    LoadNordicCargoCertificate = False
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function FormatCertificateNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCertificateNo = ""
        Exit Function
    End If
    FormatCertificateNo = Trim$(CStr(v))
End Function

Private Function LoadNordicCargoCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_CARGO_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicCargoCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadNordicCargoCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicCargoCertificate2", Err.Number, Err.Description
    LoadNordicCargoCertificate2 = False
End Function

