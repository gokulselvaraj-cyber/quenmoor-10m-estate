Attribute VB_Name = "modApacMarineSurveyor"
Option Explicit

' Module modApacMarineSurveyor - shared helpers for apac marine surveyor

Private Const MAX_APAC_MARINE_SURVEYOR As Long = 500
Private m_SurveyorNo As String
Private m_MarineRef As String
Private m_SettlementDate As String
Private m_CreatedTs As String
Private m_Remarks As String
Private m_PortOfLoading As String
Private m_Quantity As String
Private m_GrossWeightKg As String

Public Function CheckApacMarineSurveyor91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacMarineSurveyor91 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacMarineSurveyor91 = "REFER"
        Case cAmount > cLimit
            CheckApacMarineSurveyor91 = "REVIEW"
        Case Else
            CheckApacMarineSurveyor91 = "OK"
    End Select
End Function

Public Function FormatSurveyorNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorNo = ""
        Exit Function
    End If
    FormatSurveyorNo = Trim$(CStr(v))
End Function

Private Function LoadApacMarineSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacMarineSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadApacMarineSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacMarineSurveyor", Err.Number, Err.Description
    LoadApacMarineSurveyor = False
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckApacMarineSurveyor1(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacMarineSurveyor1 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacMarineSurveyor1 = "REFER"
        Case cAmount > cLimit
            CheckApacMarineSurveyor1 = "REVIEW"
        Case Else
            CheckApacMarineSurveyor1 = "OK"
    End Select
End Function

Private Function LoadApacMarineSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacMarineSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadApacMarineSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacMarineSurveyor2", Err.Number, Err.Description
    LoadApacMarineSurveyor2 = False
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadApacMarineSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacMarineSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadApacMarineSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacMarineSurveyor3", Err.Number, Err.Description
    LoadApacMarineSurveyor3 = False
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Private Function LoadApacMarineSurveyor4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacMarineSurveyor4 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadApacMarineSurveyor4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacMarineSurveyor4", Err.Number, Err.Description
    LoadApacMarineSurveyor4 = False
End Function

Public Function CheckApacMarineSurveyor24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacMarineSurveyor24 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacMarineSurveyor24 = "REFER"
        Case cAmount > cLimit
            CheckApacMarineSurveyor24 = "REVIEW"
        Case Else
            CheckApacMarineSurveyor24 = "OK"
    End Select
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Private Function LoadApacMarineSurveyor5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacMarineSurveyor5 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadApacMarineSurveyor5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacMarineSurveyor5", Err.Number, Err.Description
    LoadApacMarineSurveyor5 = False
End Function

