Attribute VB_Name = "modEmeaTransitSurveyor"
Option Explicit

' Module modEmeaTransitSurveyor - shared helpers for emea transit surveyor

Private Const MAX_EMEA_TRANSIT_SURVEYO As Long = 500
Private m_SurveyorNo As String
Private m_TransitRef As String
Private m_NetAmount As String
Private m_StatusCode As String
Private m_CountryCode As String
Private m_EffectiveDate As String
Private m_Priority As String
Private m_BrokerRef As String

Public Function FormatTransitRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTransitRef = ""
        Exit Function
    End If
    FormatTransitRef = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckEmeaTransitSurveyor90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitSurveyor90 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaTransitSurveyor90 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitSurveyor90 = "REVIEW"
        Case Else
            CheckEmeaTransitSurveyor90 = "OK"
    End Select
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Private Function LoadEmeaTransitSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaTransitSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitSurveyor", Err.Number, Err.Description
    LoadEmeaTransitSurveyor = False
End Function

Public Function FormatSurveyorNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorNo = ""
        Exit Function
    End If
    FormatSurveyorNo = Trim$(CStr(v))
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function CheckEmeaTransitSurveyor27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitSurveyor27 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaTransitSurveyor27 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitSurveyor27 = "REVIEW"
        Case Else
            CheckEmeaTransitSurveyor27 = "OK"
    End Select
End Function

Public Function FormatBrokerRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef2 = ""
        Exit Function
    End If
    FormatBrokerRef2 = Trim$(CStr(v))
End Function

Private Function LoadEmeaTransitSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaTransitSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitSurveyor2", Err.Number, Err.Description
    LoadEmeaTransitSurveyor2 = False
End Function

Public Function FormatCreatedBy2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy2 = ""
        Exit Function
    End If
    FormatCreatedBy2 = Trim$(CStr(v))
End Function

Private Function LoadEmeaTransitSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaTransitSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitSurveyor3", Err.Number, Err.Description
    LoadEmeaTransitSurveyor3 = False
End Function

Public Function FormatCreatedBy3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy3 = ""
        Exit Function
    End If
    FormatCreatedBy3 = Trim$(CStr(v))
End Function

Private Function LoadEmeaTransitSurveyor4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitSurveyor4 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaTransitSurveyor4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitSurveyor4", Err.Number, Err.Description
    LoadEmeaTransitSurveyor4 = False
End Function

