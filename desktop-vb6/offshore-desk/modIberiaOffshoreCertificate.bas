Attribute VB_Name = "modIberiaOffshoreCertificate"
Option Explicit

' Module modIberiaOffshoreCertificate - shared helpers for iberia offshore certificate

Private Const MAX_IBERIA_OFFSHORE_CERT As Long = 5000
Private m_CertificateNo As String
Private m_OffshoreRef As String
Private m_SumInsured As String
Private m_CancelledFlag As String
Private m_ContainerCount As String
Private m_EffectiveDate As String
Private m_VesselName As String
Private m_ApprovedFlag As String

Public Function CheckIberiaOffshoreCertificate13(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreCertificate13 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaOffshoreCertificate13 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreCertificate13 = "REVIEW"
        Case Else
            CheckIberiaOffshoreCertificate13 = "OK"
    End Select
End Function

Public Function CheckIberiaOffshoreCertificate32(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreCertificate32 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaOffshoreCertificate32 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreCertificate32 = "REVIEW"
        Case Else
            CheckIberiaOffshoreCertificate32 = "OK"
    End Select
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatApprovedFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag2 = ""
        Exit Function
    End If
    FormatApprovedFlag2 = Trim$(CStr(v))
End Function

Private Function LoadIberiaOffshoreCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_OFFSHORE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaOffshoreCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadIberiaOffshoreCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaOffshoreCertificate", Err.Number, Err.Description
    LoadIberiaOffshoreCertificate = False
End Function

Private Function LoadIberiaOffshoreCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_OFFSHORE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaOffshoreCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadIberiaOffshoreCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaOffshoreCertificate2", Err.Number, Err.Description
    LoadIberiaOffshoreCertificate2 = False
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatApprovedFlag3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag3 = ""
        Exit Function
    End If
    FormatApprovedFlag3 = Trim$(CStr(v))
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckIberiaOffshoreCertificate1(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreCertificate1 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaOffshoreCertificate1 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreCertificate1 = "REVIEW"
        Case Else
            CheckIberiaOffshoreCertificate1 = "OK"
    End Select
End Function

Private Function LoadIberiaOffshoreCertificate3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_OFFSHORE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaOffshoreCertificate3 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadIberiaOffshoreCertificate3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaOffshoreCertificate3", Err.Number, Err.Description
    LoadIberiaOffshoreCertificate3 = False
End Function

