Attribute VB_Name = "modEmeaFleetRetrocession"
Option Explicit

' Module modEmeaFleetRetrocession - shared helpers for emea fleet retrocession

Private Const MAX_EMEA_FLEET_RETROCESS As Long = 20000
Private m_RetrocessionNo As String
Private m_FleetRef As String
Private m_ApprovedFlag As String
Private m_ReserveAmount As String
Private m_PortOfLoading As String
Private m_InsuredName As String
Private m_ContactEmail As String
Private m_BrokerRef As String

Public Function CheckEmeaFleetRetrocession27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetRetrocession27 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetRetrocession27 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetRetrocession27 = "REVIEW"
        Case Else
            CheckEmeaFleetRetrocession27 = "OK"
    End Select
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadEmeaFleetRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaFleetRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetRetrocession", Err.Number, Err.Description
    LoadEmeaFleetRetrocession = False
End Function

Public Function CheckEmeaFleetRetrocession34(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetRetrocession34 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaFleetRetrocession34 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetRetrocession34 = "REVIEW"
        Case Else
            CheckEmeaFleetRetrocession34 = "OK"
    End Select
End Function

Public Function CheckEmeaFleetRetrocession64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetRetrocession64 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetRetrocession64 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetRetrocession64 = "REVIEW"
        Case Else
            CheckEmeaFleetRetrocession64 = "OK"
    End Select
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function CheckEmeaFleetRetrocession67(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetRetrocession67 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetRetrocession67 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetRetrocession67 = "REVIEW"
        Case Else
            CheckEmeaFleetRetrocession67 = "OK"
    End Select
End Function

Private Function LoadEmeaFleetRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaFleetRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetRetrocession2", Err.Number, Err.Description
    LoadEmeaFleetRetrocession2 = False
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatFleetRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef2 = ""
        Exit Function
    End If
    FormatFleetRef2 = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Private Function LoadEmeaFleetRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaFleetRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetRetrocession3", Err.Number, Err.Description
    LoadEmeaFleetRetrocession3 = False
End Function

Private Function LoadEmeaFleetRetrocession4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetRetrocession4 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaFleetRetrocession4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetRetrocession4", Err.Number, Err.Description
    LoadEmeaFleetRetrocession4 = False
End Function

Public Function FormatEffectiveDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate2 = ""
        Exit Function
    End If
    FormatEffectiveDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

