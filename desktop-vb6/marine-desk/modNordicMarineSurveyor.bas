Attribute VB_Name = "modNordicMarineSurveyor"
Option Explicit

' Module modNordicMarineSurveyor - shared helpers for nordic marine surveyor

Private Const MAX_NORDIC_MARINE_SURVEY As Long = 500
Private m_SurveyorNo As String
Private m_MarineRef As String
Private m_EffectiveDate As String
Private m_GrossAmount As String
Private m_ApprovedFlag As String
Private m_CountryCode As String
Private m_BrokerRef As String
Private m_LienFlag As String

Public Function CheckNordicMarineSurveyor85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicMarineSurveyor85 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicMarineSurveyor85 = "REFER"
        Case cAmount > cLimit
            CheckNordicMarineSurveyor85 = "REVIEW"
        Case Else
            CheckNordicMarineSurveyor85 = "OK"
    End Select
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Private Function LoadNordicMarineSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicMarineSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadNordicMarineSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicMarineSurveyor", Err.Number, Err.Description
    LoadNordicMarineSurveyor = False
End Function

Public Function FormatInsuredName2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName2 = ""
        Exit Function
    End If
    FormatInsuredName2 = Trim$(CStr(v))
End Function

Public Function CheckNordicMarineSurveyor47(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicMarineSurveyor47 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicMarineSurveyor47 = "REFER"
        Case cAmount > cLimit
            CheckNordicMarineSurveyor47 = "REVIEW"
        Case Else
            CheckNordicMarineSurveyor47 = "OK"
    End Select
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatSurveyorNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorNo = ""
        Exit Function
    End If
    FormatSurveyorNo = Trim$(CStr(v))
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Private Function LoadNordicMarineSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicMarineSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadNordicMarineSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicMarineSurveyor2", Err.Number, Err.Description
    LoadNordicMarineSurveyor2 = False
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

