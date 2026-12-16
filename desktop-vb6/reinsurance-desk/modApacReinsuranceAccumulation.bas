Attribute VB_Name = "modApacReinsuranceAccumulation"
Option Explicit

' Module modApacReinsuranceAccumulation - shared helpers for apac reinsurance accumulation

Private Const MAX_APAC_REINSURANCE_ACC As Long = 500
Private m_AccumulationNo As String
Private m_ReinsuranceRef As String
Private m_GrossWeightKg As String
Private m_VesselName As String
Private m_UpdatedTs As String
Private m_ReserveAmount As String
Private m_SurveyorRef As String
Private m_SumInsured As String

Private Function LoadApacReinsuranceAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadApacReinsuranceAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceAccumulation", Err.Number, Err.Description
    LoadApacReinsuranceAccumulation = False
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadApacReinsuranceAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadApacReinsuranceAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceAccumulation2", Err.Number, Err.Description
    LoadApacReinsuranceAccumulation2 = False
End Function

Public Function FormatCreatedBy2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy2 = ""
        Exit Function
    End If
    FormatCreatedBy2 = Trim$(CStr(v))
End Function

Public Function CheckApacReinsuranceAccumulation36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceAccumulation36 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacReinsuranceAccumulation36 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceAccumulation36 = "REVIEW"
        Case Else
            CheckApacReinsuranceAccumulation36 = "OK"
    End Select
End Function

Public Function CheckApacReinsuranceAccumulation59(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceAccumulation59 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacReinsuranceAccumulation59 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceAccumulation59 = "REVIEW"
        Case Else
            CheckApacReinsuranceAccumulation59 = "OK"
    End Select
End Function

Private Function LoadApacReinsuranceAccumulation3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceAccumulation3 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadApacReinsuranceAccumulation3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceAccumulation3", Err.Number, Err.Description
    LoadApacReinsuranceAccumulation3 = False
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatGrossWeightKg2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg2 = ""
        Exit Function
    End If
    FormatGrossWeightKg2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckApacReinsuranceAccumulation62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceAccumulation62 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacReinsuranceAccumulation62 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceAccumulation62 = "REVIEW"
        Case Else
            CheckApacReinsuranceAccumulation62 = "OK"
    End Select
End Function

