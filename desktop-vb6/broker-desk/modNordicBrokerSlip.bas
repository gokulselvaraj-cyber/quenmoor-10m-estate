Attribute VB_Name = "modNordicBrokerSlip"
Option Explicit

' Module modNordicBrokerSlip - shared helpers for nordic broker slip

Private Const MAX_NORDIC_BROKER_SLIP As Long = 20000
Private m_SlipNo As String
Private m_BrokerRef As String
Private m_GrossAmount As String
Private m_SettlementDate As String
Private m_ContainerCount As String
Private m_Quantity As String
Private m_StatusCode As String
Private m_VoyageRef As String

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Private Function LoadNordicBrokerSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadNordicBrokerSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerSlip", Err.Number, Err.Description
    LoadNordicBrokerSlip = False
End Function

Private Function LoadNordicBrokerSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadNordicBrokerSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerSlip2", Err.Number, Err.Description
    LoadNordicBrokerSlip2 = False
End Function

Private Function LoadNordicBrokerSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadNordicBrokerSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerSlip3", Err.Number, Err.Description
    LoadNordicBrokerSlip3 = False
End Function

Private Function LoadNordicBrokerSlip4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerSlip4 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadNordicBrokerSlip4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerSlip4", Err.Number, Err.Description
    LoadNordicBrokerSlip4 = False
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatQuantity2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity2 = ""
        Exit Function
    End If
    FormatQuantity2 = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

