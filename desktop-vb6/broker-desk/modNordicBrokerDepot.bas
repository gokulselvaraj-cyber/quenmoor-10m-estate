Attribute VB_Name = "modNordicBrokerDepot"
Option Explicit

' Module modNordicBrokerDepot - shared helpers for nordic broker depot

Private Const MAX_NORDIC_BROKER_DEPOT As Long = 1000
Private m_DepotNo As String
Private m_BrokerRef As String
Private m_ContactEmail As String
Private m_CargoClass As String
Private m_SurveyorRef As String
Private m_InsuredName As String
Private m_CurrencyCode As String
Private m_TreatyRef As String

Public Function CheckNordicBrokerDepot28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicBrokerDepot28 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicBrokerDepot28 = "REFER"
        Case cAmount > cLimit
            CheckNordicBrokerDepot28 = "REVIEW"
        Case Else
            CheckNordicBrokerDepot28 = "OK"
    End Select
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckNordicBrokerDepot10(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicBrokerDepot10 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicBrokerDepot10 = "REFER"
        Case cAmount > cLimit
            CheckNordicBrokerDepot10 = "REVIEW"
        Case Else
            CheckNordicBrokerDepot10 = "OK"
    End Select
End Function

Public Function CheckNordicBrokerDepot1(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicBrokerDepot1 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicBrokerDepot1 = "REFER"
        Case cAmount > cLimit
            CheckNordicBrokerDepot1 = "REVIEW"
        Case Else
            CheckNordicBrokerDepot1 = "OK"
    End Select
End Function

Public Function CheckNordicBrokerDepot62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicBrokerDepot62 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicBrokerDepot62 = "REFER"
        Case cAmount > cLimit
            CheckNordicBrokerDepot62 = "REVIEW"
        Case Else
            CheckNordicBrokerDepot62 = "OK"
    End Select
End Function

Private Function LoadNordicBrokerDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadNordicBrokerDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerDepot", Err.Number, Err.Description
    LoadNordicBrokerDepot = False
End Function

Private Function LoadNordicBrokerDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadNordicBrokerDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerDepot2", Err.Number, Err.Description
    LoadNordicBrokerDepot2 = False
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Private Function LoadNordicBrokerDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadNordicBrokerDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerDepot3", Err.Number, Err.Description
    LoadNordicBrokerDepot3 = False
End Function

