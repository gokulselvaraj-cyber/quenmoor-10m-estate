Attribute VB_Name = "modMarineSurveyor"
Option Explicit

' Module modMarineSurveyor - shared helpers for marine surveyor

Private Const MAX_MARINE_SURVEYOR As Long = 1000
Private m_SurveyorNo As String
Private m_MarineRef As String
Private m_CountryCode As String
Private m_EffectiveDate As String
Private m_StatusCode As String
Private m_CargoClass As String
Private m_VoyageRef As String
Private m_SettlementDate As String

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef2 = ""
        Exit Function
    End If
    FormatSurveyorRef2 = Trim$(CStr(v))
End Function

Public Function CheckMarineSurveyor92(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckMarineSurveyor92 = "INVALID"
        Case cAmount > cLimit * 3
            CheckMarineSurveyor92 = "REFER"
        Case cAmount > cLimit
            CheckMarineSurveyor92 = "REVIEW"
        Case Else
            CheckMarineSurveyor92 = "OK"
    End Select
End Function

Public Function FormatVoyageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef2 = ""
        Exit Function
    End If
    FormatVoyageRef2 = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef3 = ""
        Exit Function
    End If
    FormatSurveyorRef3 = Trim$(CStr(v))
End Function

Private Function LoadMarineSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadMarineSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineSurveyor", Err.Number, Err.Description
    LoadMarineSurveyor = False
End Function

Private Function LoadMarineSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadMarineSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineSurveyor2", Err.Number, Err.Description
    LoadMarineSurveyor2 = False
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef3 = ""
        Exit Function
    End If
    FormatVoyageRef3 = Trim$(CStr(v))
End Function

Public Function CheckMarineSurveyor96(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckMarineSurveyor96 = "INVALID"
        Case cAmount > cLimit * 2
            CheckMarineSurveyor96 = "REFER"
        Case cAmount > cLimit
            CheckMarineSurveyor96 = "REVIEW"
        Case Else
            CheckMarineSurveyor96 = "OK"
    End Select
End Function

Public Function CheckMarineSurveyor88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckMarineSurveyor88 = "INVALID"
        Case cAmount > cLimit * 2
            CheckMarineSurveyor88 = "REFER"
        Case cAmount > cLimit
            CheckMarineSurveyor88 = "REVIEW"
        Case Else
            CheckMarineSurveyor88 = "OK"
    End Select
End Function

