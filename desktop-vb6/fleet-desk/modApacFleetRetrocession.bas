Attribute VB_Name = "modApacFleetRetrocession"
Option Explicit

' Module modApacFleetRetrocession - shared helpers for apac fleet retrocession

Private Const MAX_APAC_FLEET_RETROCESS As Long = 1000
Private m_RetrocessionNo As String
Private m_FleetRef As String
Private m_SettlementDate As String
Private m_CreatedBy As String
Private m_SurveyorRef As String
Private m_CargoClass As String
Private m_InsuredName As String
Private m_NetAmount As String

Private Function LoadApacFleetRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadApacFleetRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetRetrocession", Err.Number, Err.Description
    LoadApacFleetRetrocession = False
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function CheckApacFleetRetrocession31(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetRetrocession31 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacFleetRetrocession31 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetRetrocession31 = "REVIEW"
        Case Else
            CheckApacFleetRetrocession31 = "OK"
    End Select
End Function

Private Function LoadApacFleetRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadApacFleetRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetRetrocession2", Err.Number, Err.Description
    LoadApacFleetRetrocession2 = False
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckApacFleetRetrocession35(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetRetrocession35 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacFleetRetrocession35 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetRetrocession35 = "REVIEW"
        Case Else
            CheckApacFleetRetrocession35 = "OK"
    End Select
End Function

Public Function FormatRetrocessionNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRetrocessionNo = ""
        Exit Function
    End If
    FormatRetrocessionNo = Trim$(CStr(v))
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Public Function FormatFleetRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef2 = ""
        Exit Function
    End If
    FormatFleetRef2 = Trim$(CStr(v))
End Function

Private Function LoadApacFleetRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadApacFleetRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetRetrocession3", Err.Number, Err.Description
    LoadApacFleetRetrocession3 = False
End Function

Public Function FormatSurveyorRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef2 = ""
        Exit Function
    End If
    FormatSurveyorRef2 = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef3 = ""
        Exit Function
    End If
    FormatSurveyorRef3 = Trim$(CStr(v))
End Function

Private Function LoadApacFleetRetrocession4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetRetrocession4 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadApacFleetRetrocession4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetRetrocession4", Err.Number, Err.Description
    LoadApacFleetRetrocession4 = False
End Function

Public Function CheckApacFleetRetrocession69(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetRetrocession69 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacFleetRetrocession69 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetRetrocession69 = "REVIEW"
        Case Else
            CheckApacFleetRetrocession69 = "OK"
    End Select
End Function

Public Function FormatFleetRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef3 = ""
        Exit Function
    End If
    FormatFleetRef3 = Trim$(CStr(v))
End Function

Private Function LoadApacFleetRetrocession5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetRetrocession5 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadApacFleetRetrocession5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetRetrocession5", Err.Number, Err.Description
    LoadApacFleetRetrocession5 = False
End Function

