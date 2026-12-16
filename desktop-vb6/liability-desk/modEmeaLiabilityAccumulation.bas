Attribute VB_Name = "modEmeaLiabilityAccumulation"
Option Explicit

' Module modEmeaLiabilityAccumulation - shared helpers for emea liability accumulation

Private Const MAX_EMEA_LIABILITY_ACCUM As Long = 5000
Private m_AccumulationNo As String
Private m_LiabilityRef As String
Private m_PortOfDischarge As String
Private m_UpdatedTs As String
Private m_CreatedTs As String
Private m_EffectiveDate As String
Private m_GrossWeightKg As String
Private m_DeductibleAmount As String

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckEmeaLiabilityAccumulation49(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityAccumulation49 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaLiabilityAccumulation49 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityAccumulation49 = "REVIEW"
        Case Else
            CheckEmeaLiabilityAccumulation49 = "OK"
    End Select
End Function

Private Function LoadEmeaLiabilityAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadEmeaLiabilityAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityAccumulation", Err.Number, Err.Description
    LoadEmeaLiabilityAccumulation = False
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatSumInsured2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured2 = ""
        Exit Function
    End If
    FormatSumInsured2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckEmeaLiabilityAccumulation58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityAccumulation58 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaLiabilityAccumulation58 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityAccumulation58 = "REVIEW"
        Case Else
            CheckEmeaLiabilityAccumulation58 = "OK"
    End Select
End Function

Public Function CheckEmeaLiabilityAccumulation5(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityAccumulation5 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaLiabilityAccumulation5 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityAccumulation5 = "REVIEW"
        Case Else
            CheckEmeaLiabilityAccumulation5 = "OK"
    End Select
End Function

Private Function LoadEmeaLiabilityAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadEmeaLiabilityAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityAccumulation2", Err.Number, Err.Description
    LoadEmeaLiabilityAccumulation2 = False
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckEmeaLiabilityAccumulation37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityAccumulation37 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaLiabilityAccumulation37 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityAccumulation37 = "REVIEW"
        Case Else
            CheckEmeaLiabilityAccumulation37 = "OK"
    End Select
End Function

Public Function CheckEmeaLiabilityAccumulation68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityAccumulation68 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaLiabilityAccumulation68 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityAccumulation68 = "REVIEW"
        Case Else
            CheckEmeaLiabilityAccumulation68 = "OK"
    End Select
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

