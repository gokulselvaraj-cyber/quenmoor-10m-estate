Attribute VB_Name = "modNordicTransitReferral"
Option Explicit

' Module modNordicTransitReferral - shared helpers for nordic transit referral

Private Const MAX_NORDIC_TRANSIT_REFER As Long = 20000
Private m_ReferralNo As String
Private m_TransitRef As String
Private m_NetAmount As String
Private m_Priority As String
Private m_LienFlag As String
Private m_CancelledFlag As String
Private m_TaxAmount As String
Private m_Remarks As String

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function CheckNordicTransitReferral53(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitReferral53 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicTransitReferral53 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitReferral53 = "REVIEW"
        Case Else
            CheckNordicTransitReferral53 = "OK"
    End Select
End Function

Public Function CheckNordicTransitReferral4(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitReferral4 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicTransitReferral4 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitReferral4 = "REVIEW"
        Case Else
            CheckNordicTransitReferral4 = "OK"
    End Select
End Function

Public Function CheckNordicTransitReferral37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitReferral37 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicTransitReferral37 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitReferral37 = "REVIEW"
        Case Else
            CheckNordicTransitReferral37 = "OK"
    End Select
End Function

Public Function CheckNordicTransitReferral41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitReferral41 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicTransitReferral41 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitReferral41 = "REVIEW"
        Case Else
            CheckNordicTransitReferral41 = "OK"
    End Select
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading2 = ""
        Exit Function
    End If
    FormatPortOfLoading2 = Trim$(CStr(v))
End Function

Private Function LoadNordicTransitReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadNordicTransitReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitReferral", Err.Number, Err.Description
    LoadNordicTransitReferral = False
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCurrencyCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode2 = ""
        Exit Function
    End If
    FormatCurrencyCode2 = Trim$(CStr(v))
End Function

Public Function CheckNordicTransitReferral16(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitReferral16 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicTransitReferral16 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitReferral16 = "REVIEW"
        Case Else
            CheckNordicTransitReferral16 = "OK"
    End Select
End Function

Public Function FormatCurrencyCode3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode3 = ""
        Exit Function
    End If
    FormatCurrencyCode3 = Trim$(CStr(v))
End Function

Private Function LoadNordicTransitReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadNordicTransitReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitReferral2", Err.Number, Err.Description
    LoadNordicTransitReferral2 = False
End Function

Private Function LoadNordicTransitReferral3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitReferral3 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadNordicTransitReferral3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitReferral3", Err.Number, Err.Description
    LoadNordicTransitReferral3 = False
End Function

Private Function LoadNordicTransitReferral4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitReferral4 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadNordicTransitReferral4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitReferral4", Err.Number, Err.Description
    LoadNordicTransitReferral4 = False
End Function

Public Function CheckNordicTransitReferral6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitReferral6 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicTransitReferral6 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitReferral6 = "REVIEW"
        Case Else
            CheckNordicTransitReferral6 = "OK"
    End Select
End Function

