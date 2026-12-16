Attribute VB_Name = "modHullRetrocession"
Option Explicit

' Module modHullRetrocession - shared helpers for hull retrocession

Private Const MAX_HULL_RETROCESSION As Long = 500
Private m_RetrocessionNo As String
Private m_HullRef As String
Private m_CargoClass As String
Private m_ExpiryDate As String
Private m_Remarks As String
Private m_NetAmount As String
Private m_RatePct As String
Private m_CountryCode As String

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadHullRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadHullRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullRetrocession", Err.Number, Err.Description
    LoadHullRetrocession = False
End Function

Public Function FormatRatePct2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct2 = ""
        Exit Function
    End If
    FormatRatePct2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatRatePct3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct3 = ""
        Exit Function
    End If
    FormatRatePct3 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatRatePct4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct4 = ""
        Exit Function
    End If
    FormatRatePct4 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadHullRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadHullRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullRetrocession2", Err.Number, Err.Description
    LoadHullRetrocession2 = False
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function CheckHullRetrocession2(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckHullRetrocession2 = "INVALID"
        Case cAmount > cLimit * 5
            CheckHullRetrocession2 = "REFER"
        Case cAmount > cLimit
            CheckHullRetrocession2 = "REVIEW"
        Case Else
            CheckHullRetrocession2 = "OK"
    End Select
End Function

Public Function FormatRetrocessionNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRetrocessionNo = ""
        Exit Function
    End If
    FormatRetrocessionNo = Trim$(CStr(v))
End Function

Public Function CheckHullRetrocession81(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckHullRetrocession81 = "INVALID"
        Case cAmount > cLimit * 2
            CheckHullRetrocession81 = "REFER"
        Case cAmount > cLimit
            CheckHullRetrocession81 = "REVIEW"
        Case Else
            CheckHullRetrocession81 = "OK"
    End Select
End Function

Public Function FormatPriority2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority2 = ""
        Exit Function
    End If
    FormatPriority2 = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckHullRetrocession64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckHullRetrocession64 = "INVALID"
        Case cAmount > cLimit * 3
            CheckHullRetrocession64 = "REFER"
        Case cAmount > cLimit
            CheckHullRetrocession64 = "REVIEW"
        Case Else
            CheckHullRetrocession64 = "OK"
    End Select
End Function

Private Function LoadHullRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadHullRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullRetrocession3", Err.Number, Err.Description
    LoadHullRetrocession3 = False
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Public Function CheckHullRetrocession25(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckHullRetrocession25 = "INVALID"
        Case cAmount > cLimit * 5
            CheckHullRetrocession25 = "REFER"
        Case cAmount > cLimit
            CheckHullRetrocession25 = "REVIEW"
        Case Else
            CheckHullRetrocession25 = "OK"
    End Select
End Function

