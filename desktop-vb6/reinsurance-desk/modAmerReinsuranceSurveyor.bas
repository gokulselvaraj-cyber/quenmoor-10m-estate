Attribute VB_Name = "modAmerReinsuranceSurveyor"
Option Explicit

' Module modAmerReinsuranceSurveyor - shared helpers for amer reinsurance surveyor

Private Const MAX_AMER_REINSURANCE_SUR As Long = 5000
Private m_SurveyorNo As String
Private m_ReinsuranceRef As String
Private m_VesselName As String
Private m_RatePct As String
Private m_Priority As String
Private m_ContainerCount As String
Private m_VoyageRef As String
Private m_LienFlag As String

Public Function CheckAmerReinsuranceSurveyor55(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceSurveyor55 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerReinsuranceSurveyor55 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceSurveyor55 = "REVIEW"
        Case Else
            CheckAmerReinsuranceSurveyor55 = "OK"
    End Select
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckAmerReinsuranceSurveyor79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceSurveyor79 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerReinsuranceSurveyor79 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceSurveyor79 = "REVIEW"
        Case Else
            CheckAmerReinsuranceSurveyor79 = "OK"
    End Select
End Function

Private Function LoadAmerReinsuranceSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerReinsuranceSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadAmerReinsuranceSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerReinsuranceSurveyor", Err.Number, Err.Description
    LoadAmerReinsuranceSurveyor = False
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatReinsuranceRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReinsuranceRef = ""
        Exit Function
    End If
    FormatReinsuranceRef = Trim$(CStr(v))
End Function

Public Function CheckAmerReinsuranceSurveyor54(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceSurveyor54 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerReinsuranceSurveyor54 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceSurveyor54 = "REVIEW"
        Case Else
            CheckAmerReinsuranceSurveyor54 = "OK"
    End Select
End Function

Private Function LoadAmerReinsuranceSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerReinsuranceSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadAmerReinsuranceSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerReinsuranceSurveyor2", Err.Number, Err.Description
    LoadAmerReinsuranceSurveyor2 = False
End Function

