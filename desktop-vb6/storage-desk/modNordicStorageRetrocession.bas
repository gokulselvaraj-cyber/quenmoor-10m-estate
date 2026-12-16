Attribute VB_Name = "modNordicStorageRetrocession"
Option Explicit

' Module modNordicStorageRetrocession - shared helpers for nordic storage retrocession

Private Const MAX_NORDIC_STORAGE_RETRO As Long = 500
Private m_RetrocessionNo As String
Private m_StorageRef As String
Private m_SumInsured As String
Private m_PortOfDischarge As String
Private m_CountryCode As String
Private m_ContactEmail As String
Private m_GrossAmount As String
Private m_LineCount As String

Public Function FormatRetrocessionNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRetrocessionNo = ""
        Exit Function
    End If
    FormatRetrocessionNo = Trim$(CStr(v))
End Function

Public Function CheckNordicStorageRetrocession53(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageRetrocession53 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicStorageRetrocession53 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageRetrocession53 = "REVIEW"
        Case Else
            CheckNordicStorageRetrocession53 = "OK"
    End Select
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatRetrocessionNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRetrocessionNo2 = ""
        Exit Function
    End If
    FormatRetrocessionNo2 = Trim$(CStr(v))
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function CheckNordicStorageRetrocession5(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageRetrocession5 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicStorageRetrocession5 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageRetrocession5 = "REVIEW"
        Case Else
            CheckNordicStorageRetrocession5 = "OK"
    End Select
End Function

Public Function CheckNordicStorageRetrocession9(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageRetrocession9 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicStorageRetrocession9 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageRetrocession9 = "REVIEW"
        Case Else
            CheckNordicStorageRetrocession9 = "OK"
    End Select
End Function

Public Function FormatRetrocessionNo3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRetrocessionNo3 = ""
        Exit Function
    End If
    FormatRetrocessionNo3 = Trim$(CStr(v))
End Function

Private Function LoadNordicStorageRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadNordicStorageRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageRetrocession", Err.Number, Err.Description
    LoadNordicStorageRetrocession = False
End Function

Public Function FormatStorageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef = ""
        Exit Function
    End If
    FormatStorageRef = Trim$(CStr(v))
End Function

Public Function CheckNordicStorageRetrocession25(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageRetrocession25 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicStorageRetrocession25 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageRetrocession25 = "REVIEW"
        Case Else
            CheckNordicStorageRetrocession25 = "OK"
    End Select
End Function

Public Function CheckNordicStorageRetrocession67(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageRetrocession67 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicStorageRetrocession67 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageRetrocession67 = "REVIEW"
        Case Else
            CheckNordicStorageRetrocession67 = "OK"
    End Select
End Function

Public Function FormatStorageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef2 = ""
        Exit Function
    End If
    FormatStorageRef2 = Trim$(CStr(v))
End Function

Private Function LoadNordicStorageRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadNordicStorageRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageRetrocession2", Err.Number, Err.Description
    LoadNordicStorageRetrocession2 = False
End Function

Public Function FormatSumInsured2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured2 = ""
        Exit Function
    End If
    FormatSumInsured2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckNordicStorageRetrocession30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageRetrocession30 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicStorageRetrocession30 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageRetrocession30 = "REVIEW"
        Case Else
            CheckNordicStorageRetrocession30 = "OK"
    End Select
End Function

Public Function CheckNordicStorageRetrocession68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageRetrocession68 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicStorageRetrocession68 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageRetrocession68 = "REVIEW"
        Case Else
            CheckNordicStorageRetrocession68 = "OK"
    End Select
End Function

