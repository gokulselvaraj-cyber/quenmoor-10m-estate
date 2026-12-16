Attribute VB_Name = "modNordicLiabilityRetrocession"
Option Explicit

' Module modNordicLiabilityRetrocession - shared helpers for nordic liability retrocession

Private Const MAX_NORDIC_LIABILITY_RET As Long = 500
Private m_RetrocessionNo As String
Private m_LiabilityRef As String
Private m_RatePct As String
Private m_PerilCode As String
Private m_TaxAmount As String
Private m_ExpiryDate As String
Private m_LineCount As String
Private m_CurrencyCode As String

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function CheckNordicLiabilityRetrocession29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicLiabilityRetrocession29 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicLiabilityRetrocession29 = "REFER"
        Case cAmount > cLimit
            CheckNordicLiabilityRetrocession29 = "REVIEW"
        Case Else
            CheckNordicLiabilityRetrocession29 = "OK"
    End Select
End Function

Public Function FormatLiabilityRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef = ""
        Exit Function
    End If
    FormatLiabilityRef = Trim$(CStr(v))
End Function

Public Function CheckNordicLiabilityRetrocession53(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicLiabilityRetrocession53 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicLiabilityRetrocession53 = "REFER"
        Case cAmount > cLimit
            CheckNordicLiabilityRetrocession53 = "REVIEW"
        Case Else
            CheckNordicLiabilityRetrocession53 = "OK"
    End Select
End Function

Private Function LoadNordicLiabilityRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadNordicLiabilityRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityRetrocession", Err.Number, Err.Description
    LoadNordicLiabilityRetrocession = False
End Function

Public Function FormatRatePct2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct2 = ""
        Exit Function
    End If
    FormatRatePct2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPerilCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode2 = ""
        Exit Function
    End If
    FormatPerilCode2 = Trim$(CStr(v))
End Function

Private Function LoadNordicLiabilityRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadNordicLiabilityRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityRetrocession2", Err.Number, Err.Description
    LoadNordicLiabilityRetrocession2 = False
End Function

Private Function LoadNordicLiabilityRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadNordicLiabilityRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityRetrocession3", Err.Number, Err.Description
    LoadNordicLiabilityRetrocession3 = False
End Function

Public Function CheckNordicLiabilityRetrocession67(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicLiabilityRetrocession67 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicLiabilityRetrocession67 = "REFER"
        Case cAmount > cLimit
            CheckNordicLiabilityRetrocession67 = "REVIEW"
        Case Else
            CheckNordicLiabilityRetrocession67 = "OK"
    End Select
End Function

Public Function CheckNordicLiabilityRetrocession37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicLiabilityRetrocession37 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicLiabilityRetrocession37 = "REFER"
        Case cAmount > cLimit
            CheckNordicLiabilityRetrocession37 = "REVIEW"
        Case Else
            CheckNordicLiabilityRetrocession37 = "OK"
    End Select
End Function

Private Function LoadNordicLiabilityRetrocession4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityRetrocession4 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadNordicLiabilityRetrocession4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityRetrocession4", Err.Number, Err.Description
    LoadNordicLiabilityRetrocession4 = False
End Function

