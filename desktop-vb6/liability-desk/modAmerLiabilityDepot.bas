Attribute VB_Name = "modAmerLiabilityDepot"
Option Explicit

' Module modAmerLiabilityDepot - shared helpers for amer liability depot

Private Const MAX_AMER_LIABILITY_DEPOT As Long = 20000
Private m_DepotNo As String
Private m_LiabilityRef As String
Private m_StatusCode As String
Private m_CargoClass As String
Private m_SurveyorRef As String
Private m_ExpiryDate As String
Private m_SumInsured As String
Private m_CreatedTs As String

Public Function CheckAmerLiabilityDepot39(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilityDepot39 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerLiabilityDepot39 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilityDepot39 = "REVIEW"
        Case Else
            CheckAmerLiabilityDepot39 = "OK"
    End Select
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerLiabilityDepot15(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilityDepot15 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerLiabilityDepot15 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilityDepot15 = "REVIEW"
        Case Else
            CheckAmerLiabilityDepot15 = "OK"
    End Select
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckAmerLiabilityDepot71(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilityDepot71 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerLiabilityDepot71 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilityDepot71 = "REVIEW"
        Case Else
            CheckAmerLiabilityDepot71 = "OK"
    End Select
End Function

Private Function LoadAmerLiabilityDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilityDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerLiabilityDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilityDepot", Err.Number, Err.Description
    LoadAmerLiabilityDepot = False
End Function

Private Function LoadAmerLiabilityDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilityDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerLiabilityDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilityDepot2", Err.Number, Err.Description
    LoadAmerLiabilityDepot2 = False
End Function

Public Function CheckAmerLiabilityDepot70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilityDepot70 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerLiabilityDepot70 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilityDepot70 = "REVIEW"
        Case Else
            CheckAmerLiabilityDepot70 = "OK"
    End Select
End Function

Public Function FormatCreatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs2 = ""
        Exit Function
    End If
    FormatCreatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckAmerLiabilityDepot73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilityDepot73 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerLiabilityDepot73 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilityDepot73 = "REVIEW"
        Case Else
            CheckAmerLiabilityDepot73 = "OK"
    End Select
End Function

