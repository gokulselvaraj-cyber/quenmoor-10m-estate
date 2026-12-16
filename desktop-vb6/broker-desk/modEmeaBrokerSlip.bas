Attribute VB_Name = "modEmeaBrokerSlip"
Option Explicit

' Module modEmeaBrokerSlip - shared helpers for emea broker slip

Private Const MAX_EMEA_BROKER_SLIP As Long = 20000
Private m_SlipNo As String
Private m_BrokerRef As String
Private m_ExpiryDate As String
Private m_PerilCode As String
Private m_Remarks As String
Private m_GrossWeightKg As String
Private m_SumInsured As String
Private m_VesselName As String

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadEmeaBrokerSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaBrokerSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadEmeaBrokerSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaBrokerSlip", Err.Number, Err.Description
    LoadEmeaBrokerSlip = False
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadEmeaBrokerSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaBrokerSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadEmeaBrokerSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaBrokerSlip2", Err.Number, Err.Description
    LoadEmeaBrokerSlip2 = False
End Function

Public Function CheckEmeaBrokerSlip29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerSlip29 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaBrokerSlip29 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerSlip29 = "REVIEW"
        Case Else
            CheckEmeaBrokerSlip29 = "OK"
    End Select
End Function

Private Function LoadEmeaBrokerSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaBrokerSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadEmeaBrokerSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaBrokerSlip3", Err.Number, Err.Description
    LoadEmeaBrokerSlip3 = False
End Function

