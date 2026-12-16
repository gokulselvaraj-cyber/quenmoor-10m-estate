Attribute VB_Name = "modNordicInlandDepot"
Option Explicit

' Module modNordicInlandDepot - shared helpers for nordic inland depot

Private Const MAX_NORDIC_INLAND_DEPOT As Long = 1000
Private m_DepotNo As String
Private m_InlandRef As String
Private m_Priority As String
Private m_BrokerRef As String
Private m_SumInsured As String
Private m_DeductibleAmount As String
Private m_VoyageRef As String
Private m_UpdatedTs As String

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicInlandDepot66(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandDepot66 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicInlandDepot66 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandDepot66 = "REVIEW"
        Case Else
            CheckNordicInlandDepot66 = "OK"
    End Select
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicInlandDepot27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandDepot27 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandDepot27 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandDepot27 = "REVIEW"
        Case Else
            CheckNordicInlandDepot27 = "OK"
    End Select
End Function

Private Function LoadNordicInlandDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadNordicInlandDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandDepot", Err.Number, Err.Description
    LoadNordicInlandDepot = False
End Function

Public Function CheckNordicInlandDepot58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandDepot58 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicInlandDepot58 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandDepot58 = "REVIEW"
        Case Else
            CheckNordicInlandDepot58 = "OK"
    End Select
End Function

Public Function CheckNordicInlandDepot6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandDepot6 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandDepot6 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandDepot6 = "REVIEW"
        Case Else
            CheckNordicInlandDepot6 = "OK"
    End Select
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Private Function LoadNordicInlandDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadNordicInlandDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandDepot2", Err.Number, Err.Description
    LoadNordicInlandDepot2 = False
End Function

Public Function CheckNordicInlandDepot38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandDepot38 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandDepot38 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandDepot38 = "REVIEW"
        Case Else
            CheckNordicInlandDepot38 = "OK"
    End Select
End Function

Private Function LoadNordicInlandDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadNordicInlandDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandDepot3", Err.Number, Err.Description
    LoadNordicInlandDepot3 = False
End Function

Public Function FormatGrossWeightKg2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg2 = ""
        Exit Function
    End If
    FormatGrossWeightKg2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatGrossWeightKg3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg3 = ""
        Exit Function
    End If
    FormatGrossWeightKg3 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatInlandRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef = ""
        Exit Function
    End If
    FormatInlandRef = Trim$(CStr(v))
End Function

Private Function LoadNordicInlandDepot4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandDepot4 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadNordicInlandDepot4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandDepot4", Err.Number, Err.Description
    LoadNordicInlandDepot4 = False
End Function

Private Function LoadNordicInlandDepot5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandDepot5 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadNordicInlandDepot5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandDepot5", Err.Number, Err.Description
    LoadNordicInlandDepot5 = False
End Function

