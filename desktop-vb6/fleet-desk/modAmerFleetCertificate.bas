Attribute VB_Name = "modAmerFleetCertificate"
Option Explicit

' Module modAmerFleetCertificate - shared helpers for amer fleet certificate

Private Const MAX_AMER_FLEET_CERTIFICA As Long = 500
Private m_CertificateNo As String
Private m_FleetRef As String
Private m_CreatedBy As String
Private m_TaxAmount As String
Private m_BrokerRef As String
Private m_CancelledFlag As String
Private m_CargoClass As String
Private m_NetAmount As String

Public Function CheckAmerFleetCertificate31(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetCertificate31 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerFleetCertificate31 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetCertificate31 = "REVIEW"
        Case Else
            CheckAmerFleetCertificate31 = "OK"
    End Select
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function CheckAmerFleetCertificate6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetCertificate6 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerFleetCertificate6 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetCertificate6 = "REVIEW"
        Case Else
            CheckAmerFleetCertificate6 = "OK"
    End Select
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Private Function LoadAmerFleetCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_FLEET_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerFleetCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadAmerFleetCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerFleetCertificate", Err.Number, Err.Description
    LoadAmerFleetCertificate = False
End Function

Public Function CheckAmerFleetCertificate43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetCertificate43 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerFleetCertificate43 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetCertificate43 = "REVIEW"
        Case Else
            CheckAmerFleetCertificate43 = "OK"
    End Select
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadAmerFleetCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_FLEET_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerFleetCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadAmerFleetCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerFleetCertificate2", Err.Number, Err.Description
    LoadAmerFleetCertificate2 = False
End Function

Public Function CheckAmerFleetCertificate60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetCertificate60 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerFleetCertificate60 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetCertificate60 = "REVIEW"
        Case Else
            CheckAmerFleetCertificate60 = "OK"
    End Select
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Private Function LoadAmerFleetCertificate3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_FLEET_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerFleetCertificate3 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadAmerFleetCertificate3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerFleetCertificate3", Err.Number, Err.Description
    LoadAmerFleetCertificate3 = False
End Function

