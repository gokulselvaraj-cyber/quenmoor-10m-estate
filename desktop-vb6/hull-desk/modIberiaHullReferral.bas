Attribute VB_Name = "modIberiaHullReferral"
Option Explicit

' Module modIberiaHullReferral - shared helpers for iberia hull referral

Private Const MAX_IBERIA_HULL_REFERRAL As Long = 1000
Private m_ReferralNo As String
Private m_HullRef As String
Private m_CancelledFlag As String
Private m_CreatedTs As String
Private m_ContainerCount As String
Private m_BrokerRef As String
Private m_CountryCode As String
Private m_DeductibleAmount As String

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function FormatCurrencyCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode2 = ""
        Exit Function
    End If
    FormatCurrencyCode2 = Trim$(CStr(v))
End Function

Public Function CheckIberiaHullReferral58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullReferral58 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaHullReferral58 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullReferral58 = "REVIEW"
        Case Else
            CheckIberiaHullReferral58 = "OK"
    End Select
End Function

Public Function CheckIberiaHullReferral19(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullReferral19 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaHullReferral19 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullReferral19 = "REVIEW"
        Case Else
            CheckIberiaHullReferral19 = "OK"
    End Select
End Function

Private Function LoadIberiaHullReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_HULL_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaHullReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadIberiaHullReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaHullReferral", Err.Number, Err.Description
    LoadIberiaHullReferral = False
End Function

Public Function CheckIberiaHullReferral1(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullReferral1 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaHullReferral1 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullReferral1 = "REVIEW"
        Case Else
            CheckIberiaHullReferral1 = "OK"
    End Select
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

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckIberiaHullReferral85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullReferral85 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaHullReferral85 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullReferral85 = "REVIEW"
        Case Else
            CheckIberiaHullReferral85 = "OK"
    End Select
End Function

Public Function CheckIberiaHullReferral87(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullReferral87 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaHullReferral87 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullReferral87 = "REVIEW"
        Case Else
            CheckIberiaHullReferral87 = "OK"
    End Select
End Function

Private Function LoadIberiaHullReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_HULL_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaHullReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadIberiaHullReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaHullReferral2", Err.Number, Err.Description
    LoadIberiaHullReferral2 = False
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatCurrencyCode3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode3 = ""
        Exit Function
    End If
    FormatCurrencyCode3 = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatCreatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs2 = ""
        Exit Function
    End If
    FormatCreatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadIberiaHullReferral3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_HULL_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaHullReferral3 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadIberiaHullReferral3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaHullReferral3", Err.Number, Err.Description
    LoadIberiaHullReferral3 = False
End Function

