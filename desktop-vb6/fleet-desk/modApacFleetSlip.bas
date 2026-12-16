Attribute VB_Name = "modApacFleetSlip"
Option Explicit

' Module modApacFleetSlip - shared helpers for apac fleet slip

Private Const MAX_APAC_FLEET_SLIP As Long = 20000
Private m_SlipNo As String
Private m_FleetRef As String
Private m_NetAmount As String
Private m_InsuredName As String
Private m_TaxAmount As String
Private m_CountryCode As String
Private m_SurveyorRef As String
Private m_DeductibleAmount As String

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatNetAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount2 = ""
        Exit Function
    End If
    FormatNetAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadApacFleetSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadApacFleetSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetSlip", Err.Number, Err.Description
    LoadApacFleetSlip = False
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function CheckApacFleetSlip55(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetSlip55 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacFleetSlip55 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetSlip55 = "REVIEW"
        Case Else
            CheckApacFleetSlip55 = "OK"
    End Select
End Function

Private Function LoadApacFleetSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadApacFleetSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetSlip2", Err.Number, Err.Description
    LoadApacFleetSlip2 = False
End Function

Public Function FormatNetAmount3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount3 = ""
        Exit Function
    End If
    FormatNetAmount3 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatNetAmount4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount4 = ""
        Exit Function
    End If
    FormatNetAmount4 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadApacFleetSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadApacFleetSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetSlip3", Err.Number, Err.Description
    LoadApacFleetSlip3 = False
End Function

Private Function LoadApacFleetSlip4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetSlip4 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadApacFleetSlip4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetSlip4", Err.Number, Err.Description
    LoadApacFleetSlip4 = False
End Function

Public Function CheckApacFleetSlip59(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetSlip59 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacFleetSlip59 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetSlip59 = "REVIEW"
        Case Else
            CheckApacFleetSlip59 = "OK"
    End Select
End Function

Public Function CheckApacFleetSlip17(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetSlip17 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacFleetSlip17 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetSlip17 = "REVIEW"
        Case Else
            CheckApacFleetSlip17 = "OK"
    End Select
End Function

Private Function LoadApacFleetSlip5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetSlip5 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadApacFleetSlip5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetSlip5", Err.Number, Err.Description
    LoadApacFleetSlip5 = False
End Function

