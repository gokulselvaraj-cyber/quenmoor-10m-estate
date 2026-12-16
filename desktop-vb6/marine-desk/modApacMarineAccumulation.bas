Attribute VB_Name = "modApacMarineAccumulation"
Option Explicit

' Module modApacMarineAccumulation - shared helpers for apac marine accumulation

Private Const MAX_APAC_MARINE_ACCUMULA As Long = 1000
Private m_AccumulationNo As String
Private m_MarineRef As String
Private m_UpdatedTs As String
Private m_DeductibleAmount As String
Private m_GrossAmount As String
Private m_EffectiveDate As String
Private m_TaxAmount As String
Private m_SurveyorRef As String

Public Function CheckApacMarineAccumulation70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacMarineAccumulation70 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacMarineAccumulation70 = "REFER"
        Case cAmount > cLimit
            CheckApacMarineAccumulation70 = "REVIEW"
        Case Else
            CheckApacMarineAccumulation70 = "OK"
    End Select
End Function

Public Function CheckApacMarineAccumulation7(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacMarineAccumulation7 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacMarineAccumulation7 = "REFER"
        Case cAmount > cLimit
            CheckApacMarineAccumulation7 = "REVIEW"
        Case Else
            CheckApacMarineAccumulation7 = "OK"
    End Select
End Function

Public Function FormatAccumulationNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatAccumulationNo = ""
        Exit Function
    End If
    FormatAccumulationNo = Trim$(CStr(v))
End Function

Public Function FormatMarineRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef = ""
        Exit Function
    End If
    FormatMarineRef = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckApacMarineAccumulation78(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacMarineAccumulation78 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacMarineAccumulation78 = "REFER"
        Case cAmount > cLimit
            CheckApacMarineAccumulation78 = "REVIEW"
        Case Else
            CheckApacMarineAccumulation78 = "OK"
    End Select
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadApacMarineAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_MARINE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacMarineAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadApacMarineAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacMarineAccumulation", Err.Number, Err.Description
    LoadApacMarineAccumulation = False
End Function

