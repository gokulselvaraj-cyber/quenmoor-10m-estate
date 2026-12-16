Attribute VB_Name = "modAmerOffshoreReferral"
Option Explicit

' Module modAmerOffshoreReferral - shared helpers for amer offshore referral

Private Const MAX_AMER_OFFSHORE_REFERR As Long = 500
Private m_ReferralNo As String
Private m_OffshoreRef As String
Private m_PortOfDischarge As String
Private m_NetAmount As String
Private m_CreatedTs As String
Private m_BrokerRef As String
Private m_ReserveAmount As String
Private m_Priority As String

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckAmerOffshoreReferral92(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreReferral92 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerOffshoreReferral92 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreReferral92 = "REVIEW"
        Case Else
            CheckAmerOffshoreReferral92 = "OK"
    End Select
End Function

Public Function CheckAmerOffshoreReferral95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreReferral95 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerOffshoreReferral95 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreReferral95 = "REVIEW"
        Case Else
            CheckAmerOffshoreReferral95 = "OK"
    End Select
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerOffshoreReferral62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreReferral62 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerOffshoreReferral62 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreReferral62 = "REVIEW"
        Case Else
            CheckAmerOffshoreReferral62 = "OK"
    End Select
End Function

Private Function LoadAmerOffshoreReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadAmerOffshoreReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreReferral", Err.Number, Err.Description
    LoadAmerOffshoreReferral = False
End Function

Public Function FormatOffshoreRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef = ""
        Exit Function
    End If
    FormatOffshoreRef = Trim$(CStr(v))
End Function

Public Function CheckAmerOffshoreReferral94(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreReferral94 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerOffshoreReferral94 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreReferral94 = "REVIEW"
        Case Else
            CheckAmerOffshoreReferral94 = "OK"
    End Select
End Function

Public Function CheckAmerOffshoreReferral38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreReferral38 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerOffshoreReferral38 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreReferral38 = "REVIEW"
        Case Else
            CheckAmerOffshoreReferral38 = "OK"
    End Select
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatReserveAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount2 = ""
        Exit Function
    End If
    FormatReserveAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadAmerOffshoreReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadAmerOffshoreReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreReferral2", Err.Number, Err.Description
    LoadAmerOffshoreReferral2 = False
End Function

Public Function FormatReferralNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReferralNo = ""
        Exit Function
    End If
    FormatReferralNo = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount3 = ""
        Exit Function
    End If
    FormatReserveAmount3 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatReserveAmount4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount4 = ""
        Exit Function
    End If
    FormatReserveAmount4 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerOffshoreReferral68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreReferral68 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerOffshoreReferral68 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreReferral68 = "REVIEW"
        Case Else
            CheckAmerOffshoreReferral68 = "OK"
    End Select
End Function

Public Function FormatReserveAmount5(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount5 = ""
        Exit Function
    End If
    FormatReserveAmount5 = Format$(CCur(v), "#,##0.00")
End Function

