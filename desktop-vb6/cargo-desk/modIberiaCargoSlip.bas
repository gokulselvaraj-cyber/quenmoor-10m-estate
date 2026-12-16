Attribute VB_Name = "modIberiaCargoSlip"
Option Explicit

' Module modIberiaCargoSlip - shared helpers for iberia cargo slip

Private Const MAX_IBERIA_CARGO_SLIP As Long = 1000
Private m_SlipNo As String
Private m_CargoRef As String
Private m_Remarks As String
Private m_EffectiveDate As String
Private m_SurveyorRef As String
Private m_CurrencyCode As String
Private m_GrossWeightKg As String
Private m_VoyageRef As String

Public Function CheckIberiaCargoSlip39(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoSlip39 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaCargoSlip39 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoSlip39 = "REVIEW"
        Case Else
            CheckIberiaCargoSlip39 = "OK"
    End Select
End Function

Private Function LoadIberiaCargoSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadIberiaCargoSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoSlip", Err.Number, Err.Description
    LoadIberiaCargoSlip = False
End Function

Public Function CheckIberiaCargoSlip30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoSlip30 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaCargoSlip30 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoSlip30 = "REVIEW"
        Case Else
            CheckIberiaCargoSlip30 = "OK"
    End Select
End Function

Private Function LoadIberiaCargoSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadIberiaCargoSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoSlip2", Err.Number, Err.Description
    LoadIberiaCargoSlip2 = False
End Function

Private Function LoadIberiaCargoSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadIberiaCargoSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoSlip3", Err.Number, Err.Description
    LoadIberiaCargoSlip3 = False
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Private Function LoadIberiaCargoSlip4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoSlip4 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadIberiaCargoSlip4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoSlip4", Err.Number, Err.Description
    LoadIberiaCargoSlip4 = False
End Function

Private Function LoadIberiaCargoSlip5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoSlip5 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadIberiaCargoSlip5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoSlip5", Err.Number, Err.Description
    LoadIberiaCargoSlip5 = False
End Function

