Attribute VB_Name = "modNordicTransitSlip"
Option Explicit

' Module modNordicTransitSlip - shared helpers for nordic transit slip

Private Const MAX_NORDIC_TRANSIT_SLIP As Long = 5000
Private m_SlipNo As String
Private m_TransitRef As String
Private m_GrossAmount As String
Private m_ContactEmail As String
Private m_TreatyRef As String
Private m_ReserveAmount As String
Private m_BrokerRef As String
Private m_SurveyorRef As String

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function CheckNordicTransitSlip1(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitSlip1 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicTransitSlip1 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitSlip1 = "REVIEW"
        Case Else
            CheckNordicTransitSlip1 = "OK"
    End Select
End Function

Private Function LoadNordicTransitSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadNordicTransitSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitSlip", Err.Number, Err.Description
    LoadNordicTransitSlip = False
End Function

Private Function LoadNordicTransitSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadNordicTransitSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitSlip2", Err.Number, Err.Description
    LoadNordicTransitSlip2 = False
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicTransitSlip68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitSlip68 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicTransitSlip68 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitSlip68 = "REVIEW"
        Case Else
            CheckNordicTransitSlip68 = "OK"
    End Select
End Function

Public Function CheckNordicTransitSlip30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitSlip30 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicTransitSlip30 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitSlip30 = "REVIEW"
        Case Else
            CheckNordicTransitSlip30 = "OK"
    End Select
End Function

Public Function CheckNordicTransitSlip67(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitSlip67 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicTransitSlip67 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitSlip67 = "REVIEW"
        Case Else
            CheckNordicTransitSlip67 = "OK"
    End Select
End Function

Private Function LoadNordicTransitSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadNordicTransitSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitSlip3", Err.Number, Err.Description
    LoadNordicTransitSlip3 = False
End Function

