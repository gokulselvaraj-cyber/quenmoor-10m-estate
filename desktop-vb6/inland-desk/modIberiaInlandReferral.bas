Attribute VB_Name = "modIberiaInlandReferral"
Option Explicit

' Module modIberiaInlandReferral - shared helpers for iberia inland referral

Private Const MAX_IBERIA_INLAND_REFERR As Long = 1000
Private m_ReferralNo As String
Private m_InlandRef As String
Private m_RatePct As String
Private m_LienFlag As String
Private m_DeductibleAmount As String
Private m_PortOfDischarge As String
Private m_BrokerRef As String
Private m_VoyageRef As String

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Private Function LoadIberiaInlandReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_INLAND_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaInlandReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadIberiaInlandReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaInlandReferral", Err.Number, Err.Description
    LoadIberiaInlandReferral = False
End Function

Public Function CheckIberiaInlandReferral61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandReferral61 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaInlandReferral61 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandReferral61 = "REVIEW"
        Case Else
            CheckIberiaInlandReferral61 = "OK"
    End Select
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Private Function LoadIberiaInlandReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_INLAND_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaInlandReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadIberiaInlandReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaInlandReferral2", Err.Number, Err.Description
    LoadIberiaInlandReferral2 = False
End Function

Public Function CheckIberiaInlandReferral13(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandReferral13 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaInlandReferral13 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandReferral13 = "REVIEW"
        Case Else
            CheckIberiaInlandReferral13 = "OK"
    End Select
End Function

Public Function CheckIberiaInlandReferral71(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandReferral71 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaInlandReferral71 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandReferral71 = "REVIEW"
        Case Else
            CheckIberiaInlandReferral71 = "OK"
    End Select
End Function

Private Function LoadIberiaInlandReferral3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_INLAND_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaInlandReferral3 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadIberiaInlandReferral3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaInlandReferral3", Err.Number, Err.Description
    LoadIberiaInlandReferral3 = False
End Function

