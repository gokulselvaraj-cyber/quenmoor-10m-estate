Attribute VB_Name = "modMarineRetrocession"
Option Explicit

' Module modMarineRetrocession - shared helpers for marine retrocession

Private Const MAX_MARINE_RETROCESSION As Long = 1000
Private m_RetrocessionNo As String
Private m_MarineRef As String
Private m_TreatyRef As String
Private m_InsuredName As String
Private m_LienFlag As String
Private m_SettlementDate As String
Private m_CountryCode As String
Private m_BrokerRef As String

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Private Function LoadMarineRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadMarineRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineRetrocession", Err.Number, Err.Description
    LoadMarineRetrocession = False
End Function

Private Function LoadMarineRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadMarineRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineRetrocession2", Err.Number, Err.Description
    LoadMarineRetrocession2 = False
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function CheckMarineRetrocession7(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckMarineRetrocession7 = "INVALID"
        Case cAmount > cLimit * 3
            CheckMarineRetrocession7 = "REFER"
        Case cAmount > cLimit
            CheckMarineRetrocession7 = "REVIEW"
        Case Else
            CheckMarineRetrocession7 = "OK"
    End Select
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatMarineRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef = ""
        Exit Function
    End If
    FormatMarineRef = Trim$(CStr(v))
End Function

Public Function FormatCreatedBy2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy2 = ""
        Exit Function
    End If
    FormatCreatedBy2 = Trim$(CStr(v))
End Function

Private Function LoadMarineRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadMarineRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineRetrocession3", Err.Number, Err.Description
    LoadMarineRetrocession3 = False
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Private Function LoadMarineRetrocession4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineRetrocession4 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadMarineRetrocession4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineRetrocession4", Err.Number, Err.Description
    LoadMarineRetrocession4 = False
End Function

Public Function FormatCountryCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode2 = ""
        Exit Function
    End If
    FormatCountryCode2 = Trim$(CStr(v))
End Function

Private Function LoadMarineRetrocession5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineRetrocession5 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadMarineRetrocession5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineRetrocession5", Err.Number, Err.Description
    LoadMarineRetrocession5 = False
End Function

