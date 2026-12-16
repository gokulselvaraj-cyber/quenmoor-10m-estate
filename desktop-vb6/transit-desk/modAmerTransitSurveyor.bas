Attribute VB_Name = "modAmerTransitSurveyor"
Option Explicit

' Module modAmerTransitSurveyor - shared helpers for amer transit surveyor

Private Const MAX_AMER_TRANSIT_SURVEYO As Long = 20000
Private m_SurveyorNo As String
Private m_TransitRef As String
Private m_DeductibleAmount As String
Private m_GrossAmount As String
Private m_GrossWeightKg As String
Private m_CountryCode As String
Private m_VoyageRef As String
Private m_EffectiveDate As String

Private Function LoadAmerTransitSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerTransitSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitSurveyor", Err.Number, Err.Description
    LoadAmerTransitSurveyor = False
End Function

Public Function CheckAmerTransitSurveyor49(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerTransitSurveyor49 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerTransitSurveyor49 = "REFER"
        Case cAmount > cLimit
            CheckAmerTransitSurveyor49 = "REVIEW"
        Case Else
            CheckAmerTransitSurveyor49 = "OK"
    End Select
End Function

Public Function FormatSurveyorNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorNo = ""
        Exit Function
    End If
    FormatSurveyorNo = Trim$(CStr(v))
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatDeductibleAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount2 = ""
        Exit Function
    End If
    FormatDeductibleAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadAmerTransitSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerTransitSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitSurveyor2", Err.Number, Err.Description
    LoadAmerTransitSurveyor2 = False
End Function

Public Function FormatDeductibleAmount3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount3 = ""
        Exit Function
    End If
    FormatDeductibleAmount3 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadAmerTransitSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerTransitSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitSurveyor3", Err.Number, Err.Description
    LoadAmerTransitSurveyor3 = False
End Function

