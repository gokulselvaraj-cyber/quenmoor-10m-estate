Attribute VB_Name = "modAmerBrokerRetrocession"
Option Explicit

' Module modAmerBrokerRetrocession - shared helpers for amer broker retrocession

Private Const MAX_AMER_BROKER_RETROCES As Long = 20000
Private m_RetrocessionNo As String
Private m_BrokerRef As String
Private m_TaxAmount As String
Private m_UpdatedTs As String
Private m_ApprovedFlag As String
Private m_CountryCode As String
Private m_CreatedBy As String
Private m_CreatedTs As String

Public Function CheckAmerBrokerRetrocession98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerRetrocession98 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerBrokerRetrocession98 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerRetrocession98 = "REVIEW"
        Case Else
            CheckAmerBrokerRetrocession98 = "OK"
    End Select
End Function

Private Function LoadAmerBrokerRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerBrokerRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerRetrocession", Err.Number, Err.Description
    LoadAmerBrokerRetrocession = False
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Private Function LoadAmerBrokerRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerBrokerRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerRetrocession2", Err.Number, Err.Description
    LoadAmerBrokerRetrocession2 = False
End Function

Public Function CheckAmerBrokerRetrocession60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerRetrocession60 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerBrokerRetrocession60 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerRetrocession60 = "REVIEW"
        Case Else
            CheckAmerBrokerRetrocession60 = "OK"
    End Select
End Function

Public Function CheckAmerBrokerRetrocession21(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerRetrocession21 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerBrokerRetrocession21 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerRetrocession21 = "REVIEW"
        Case Else
            CheckAmerBrokerRetrocession21 = "OK"
    End Select
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Private Function LoadAmerBrokerRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerBrokerRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerRetrocession3", Err.Number, Err.Description
    LoadAmerBrokerRetrocession3 = False
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerBrokerRetrocession72(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerRetrocession72 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerBrokerRetrocession72 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerRetrocession72 = "REVIEW"
        Case Else
            CheckAmerBrokerRetrocession72 = "OK"
    End Select
End Function

Private Function LoadAmerBrokerRetrocession4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerRetrocession4 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerBrokerRetrocession4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerRetrocession4", Err.Number, Err.Description
    LoadAmerBrokerRetrocession4 = False
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function CheckAmerBrokerRetrocession63(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerRetrocession63 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerBrokerRetrocession63 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerRetrocession63 = "REVIEW"
        Case Else
            CheckAmerBrokerRetrocession63 = "OK"
    End Select
End Function

