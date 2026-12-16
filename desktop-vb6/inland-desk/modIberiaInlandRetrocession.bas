Attribute VB_Name = "modIberiaInlandRetrocession"
Option Explicit

' Module modIberiaInlandRetrocession - shared helpers for iberia inland retrocession

Private Const MAX_IBERIA_INLAND_RETROC As Long = 1000
Private m_RetrocessionNo As String
Private m_InlandRef As String
Private m_PortOfDischarge As String
Private m_BrokerRef As String
Private m_CountryCode As String
Private m_UpdatedTs As String
Private m_StatusCode As String
Private m_VoyageRef As String

Public Function CheckIberiaInlandRetrocession54(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandRetrocession54 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaInlandRetrocession54 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandRetrocession54 = "REVIEW"
        Case Else
            CheckIberiaInlandRetrocession54 = "OK"
    End Select
End Function

Private Function LoadIberiaInlandRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_INLAND_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaInlandRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadIberiaInlandRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaInlandRetrocession", Err.Number, Err.Description
    LoadIberiaInlandRetrocession = False
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function CheckIberiaInlandRetrocession88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandRetrocession88 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaInlandRetrocession88 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandRetrocession88 = "REVIEW"
        Case Else
            CheckIberiaInlandRetrocession88 = "OK"
    End Select
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckIberiaInlandRetrocession45(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandRetrocession45 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaInlandRetrocession45 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandRetrocession45 = "REVIEW"
        Case Else
            CheckIberiaInlandRetrocession45 = "OK"
    End Select
End Function

Public Function FormatRetrocessionNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRetrocessionNo = ""
        Exit Function
    End If
    FormatRetrocessionNo = Trim$(CStr(v))
End Function

Public Function CheckIberiaInlandRetrocession81(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandRetrocession81 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaInlandRetrocession81 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandRetrocession81 = "REVIEW"
        Case Else
            CheckIberiaInlandRetrocession81 = "OK"
    End Select
End Function

Public Function FormatInlandRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef = ""
        Exit Function
    End If
    FormatInlandRef = Trim$(CStr(v))
End Function

