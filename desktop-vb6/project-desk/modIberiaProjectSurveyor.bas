Attribute VB_Name = "modIberiaProjectSurveyor"
Option Explicit

' Module modIberiaProjectSurveyor - shared helpers for iberia project surveyor

Private Const MAX_IBERIA_PROJECT_SURVE As Long = 20000
Private m_SurveyorNo As String
Private m_ProjectRef As String
Private m_CountryCode As String
Private m_LineCount As String
Private m_StatusCode As String
Private m_CurrencyCode As String
Private m_GrossWeightKg As String
Private m_Priority As String

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckIberiaProjectSurveyor26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectSurveyor26 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaProjectSurveyor26 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectSurveyor26 = "REVIEW"
        Case Else
            CheckIberiaProjectSurveyor26 = "OK"
    End Select
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatLineCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount2 = ""
        Exit Function
    End If
    FormatLineCount2 = Trim$(CStr(v))
End Function

Public Function CheckIberiaProjectSurveyor60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectSurveyor60 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaProjectSurveyor60 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectSurveyor60 = "REVIEW"
        Case Else
            CheckIberiaProjectSurveyor60 = "OK"
    End Select
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function CheckIberiaProjectSurveyor29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectSurveyor29 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaProjectSurveyor29 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectSurveyor29 = "REVIEW"
        Case Else
            CheckIberiaProjectSurveyor29 = "OK"
    End Select
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadIberiaProjectSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadIberiaProjectSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectSurveyor", Err.Number, Err.Description
    LoadIberiaProjectSurveyor = False
End Function

Private Function LoadIberiaProjectSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadIberiaProjectSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectSurveyor2", Err.Number, Err.Description
    LoadIberiaProjectSurveyor2 = False
End Function

Public Function CheckIberiaProjectSurveyor99(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectSurveyor99 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaProjectSurveyor99 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectSurveyor99 = "REVIEW"
        Case Else
            CheckIberiaProjectSurveyor99 = "OK"
    End Select
End Function

Public Function FormatCountryCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode2 = ""
        Exit Function
    End If
    FormatCountryCode2 = Trim$(CStr(v))
End Function

Private Function LoadIberiaProjectSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadIberiaProjectSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectSurveyor3", Err.Number, Err.Description
    LoadIberiaProjectSurveyor3 = False
End Function

