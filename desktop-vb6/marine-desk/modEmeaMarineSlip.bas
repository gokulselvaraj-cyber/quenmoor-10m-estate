Attribute VB_Name = "modEmeaMarineSlip"
Option Explicit

' Module modEmeaMarineSlip - shared helpers for emea marine slip

Private Const MAX_EMEA_MARINE_SLIP As Long = 5000
Private m_SlipNo As String
Private m_MarineRef As String
Private m_SettlementDate As String
Private m_BrokerRef As String
Private m_Quantity As String
Private m_VesselName As String
Private m_DeductibleAmount As String
Private m_ContainerCount As String

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function CheckEmeaMarineSlip59(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaMarineSlip59 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaMarineSlip59 = "REFER"
        Case cAmount > cLimit
            CheckEmeaMarineSlip59 = "REVIEW"
        Case Else
            CheckEmeaMarineSlip59 = "OK"
    End Select
End Function

Public Function CheckEmeaMarineSlip25(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaMarineSlip25 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaMarineSlip25 = "REFER"
        Case cAmount > cLimit
            CheckEmeaMarineSlip25 = "REVIEW"
        Case Else
            CheckEmeaMarineSlip25 = "OK"
    End Select
End Function

Public Function FormatInsuredName2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName2 = ""
        Exit Function
    End If
    FormatInsuredName2 = Trim$(CStr(v))
End Function

Private Function LoadEmeaMarineSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_MARINE_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaMarineSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadEmeaMarineSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaMarineSlip", Err.Number, Err.Description
    LoadEmeaMarineSlip = False
End Function

Private Function LoadEmeaMarineSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_MARINE_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaMarineSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadEmeaMarineSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaMarineSlip2", Err.Number, Err.Description
    LoadEmeaMarineSlip2 = False
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadEmeaMarineSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_MARINE_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaMarineSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadEmeaMarineSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaMarineSlip3", Err.Number, Err.Description
    LoadEmeaMarineSlip3 = False
End Function

Public Function CheckEmeaMarineSlip66(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaMarineSlip66 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaMarineSlip66 = "REFER"
        Case cAmount > cLimit
            CheckEmeaMarineSlip66 = "REVIEW"
        Case Else
            CheckEmeaMarineSlip66 = "OK"
    End Select
End Function

Public Function CheckEmeaMarineSlip81(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaMarineSlip81 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaMarineSlip81 = "REFER"
        Case cAmount > cLimit
            CheckEmeaMarineSlip81 = "REVIEW"
        Case Else
            CheckEmeaMarineSlip81 = "OK"
    End Select
End Function

Private Function LoadEmeaMarineSlip4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_MARINE_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaMarineSlip4 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadEmeaMarineSlip4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaMarineSlip4", Err.Number, Err.Description
    LoadEmeaMarineSlip4 = False
End Function

