Attribute VB_Name = "modApacProjectSurveyor"
Option Explicit

' Module modApacProjectSurveyor - shared helpers for apac project surveyor

Private Const MAX_APAC_PROJECT_SURVEYO As Long = 20000
Private m_SurveyorNo As String
Private m_ProjectRef As String
Private m_CountryCode As String
Private m_GrossAmount As String
Private m_CreatedTs As String
Private m_ReserveAmount As String
Private m_SurveyorRef As String
Private m_DeductibleAmount As String

Private Function LoadApacProjectSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadApacProjectSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectSurveyor", Err.Number, Err.Description
    LoadApacProjectSurveyor = False
End Function

Public Function CheckApacProjectSurveyor44(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectSurveyor44 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacProjectSurveyor44 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectSurveyor44 = "REVIEW"
        Case Else
            CheckApacProjectSurveyor44 = "OK"
    End Select
End Function

Public Function CheckApacProjectSurveyor85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectSurveyor85 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacProjectSurveyor85 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectSurveyor85 = "REVIEW"
        Case Else
            CheckApacProjectSurveyor85 = "OK"
    End Select
End Function

Public Function CheckApacProjectSurveyor25(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectSurveyor25 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacProjectSurveyor25 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectSurveyor25 = "REVIEW"
        Case Else
            CheckApacProjectSurveyor25 = "OK"
    End Select
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatReserveAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount2 = ""
        Exit Function
    End If
    FormatReserveAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckApacProjectSurveyor38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectSurveyor38 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacProjectSurveyor38 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectSurveyor38 = "REVIEW"
        Case Else
            CheckApacProjectSurveyor38 = "OK"
    End Select
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatProjectRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatProjectRef = ""
        Exit Function
    End If
    FormatProjectRef = Trim$(CStr(v))
End Function

Public Function FormatProjectRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatProjectRef2 = ""
        Exit Function
    End If
    FormatProjectRef2 = Trim$(CStr(v))
End Function

Public Function CheckApacProjectSurveyor56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectSurveyor56 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacProjectSurveyor56 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectSurveyor56 = "REVIEW"
        Case Else
            CheckApacProjectSurveyor56 = "OK"
    End Select
End Function

Private Function LoadApacProjectSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadApacProjectSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectSurveyor2", Err.Number, Err.Description
    LoadApacProjectSurveyor2 = False
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

