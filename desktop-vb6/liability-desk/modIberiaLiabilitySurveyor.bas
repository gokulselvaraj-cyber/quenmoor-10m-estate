Attribute VB_Name = "modIberiaLiabilitySurveyor"
Option Explicit

' Module modIberiaLiabilitySurveyor - shared helpers for iberia liability surveyor

Private Const MAX_IBERIA_LIABILITY_SUR As Long = 20000
Private m_SurveyorNo As String
Private m_LiabilityRef As String
Private m_CreatedTs As String
Private m_CargoClass As String
Private m_StatusCode As String
Private m_GrossAmount As String
Private m_ReserveAmount As String
Private m_SumInsured As String

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadIberiaLiabilitySurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilitySurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadIberiaLiabilitySurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilitySurveyor", Err.Number, Err.Description
    LoadIberiaLiabilitySurveyor = False
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadIberiaLiabilitySurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilitySurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadIberiaLiabilitySurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilitySurveyor2", Err.Number, Err.Description
    LoadIberiaLiabilitySurveyor2 = False
End Function

Public Function CheckIberiaLiabilitySurveyor82(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilitySurveyor82 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaLiabilitySurveyor82 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilitySurveyor82 = "REVIEW"
        Case Else
            CheckIberiaLiabilitySurveyor82 = "OK"
    End Select
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatSumInsured2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured2 = ""
        Exit Function
    End If
    FormatSumInsured2 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadIberiaLiabilitySurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilitySurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadIberiaLiabilitySurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilitySurveyor3", Err.Number, Err.Description
    LoadIberiaLiabilitySurveyor3 = False
End Function

