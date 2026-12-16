Attribute VB_Name = "modIberiaMarineSurveyor"
Option Explicit

' Module modIberiaMarineSurveyor - shared helpers for iberia marine surveyor

Private Const MAX_IBERIA_MARINE_SURVEY As Long = 1000
Private m_SurveyorNo As String
Private m_MarineRef As String
Private m_CargoClass As String
Private m_Priority As String
Private m_PortOfLoading As String
Private m_TreatyRef As String
Private m_VesselName As String
Private m_GrossWeightKg As String

Private Function LoadIberiaMarineSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadIberiaMarineSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineSurveyor", Err.Number, Err.Description
    LoadIberiaMarineSurveyor = False
End Function

Public Function FormatMarineRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef = ""
        Exit Function
    End If
    FormatMarineRef = Trim$(CStr(v))
End Function

Public Function CheckIberiaMarineSurveyor73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineSurveyor73 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaMarineSurveyor73 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineSurveyor73 = "REVIEW"
        Case Else
            CheckIberiaMarineSurveyor73 = "OK"
    End Select
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckIberiaMarineSurveyor6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineSurveyor6 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaMarineSurveyor6 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineSurveyor6 = "REVIEW"
        Case Else
            CheckIberiaMarineSurveyor6 = "OK"
    End Select
End Function

Public Function FormatPortOfLoading2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading2 = ""
        Exit Function
    End If
    FormatPortOfLoading2 = Trim$(CStr(v))
End Function

Public Function CheckIberiaMarineSurveyor29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineSurveyor29 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaMarineSurveyor29 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineSurveyor29 = "REVIEW"
        Case Else
            CheckIberiaMarineSurveyor29 = "OK"
    End Select
End Function

Public Function FormatMarineRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef2 = ""
        Exit Function
    End If
    FormatMarineRef2 = Trim$(CStr(v))
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatTaxAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount2 = ""
        Exit Function
    End If
    FormatTaxAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Private Function LoadIberiaMarineSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadIberiaMarineSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineSurveyor2", Err.Number, Err.Description
    LoadIberiaMarineSurveyor2 = False
End Function

