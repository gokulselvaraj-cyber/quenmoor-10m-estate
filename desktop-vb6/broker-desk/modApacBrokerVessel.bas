Attribute VB_Name = "modApacBrokerVessel"
Option Explicit

' Module modApacBrokerVessel - shared helpers for apac broker vessel

Private Const MAX_APAC_BROKER_VESSEL As Long = 500
Private m_VesselNo As String
Private m_BrokerRef As String
Private m_StatusCode As String
Private m_InsuredName As String
Private m_ContainerCount As String
Private m_Priority As String
Private m_UpdatedTs As String
Private m_TreatyRef As String

Public Function FormatVesselNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselNo = ""
        Exit Function
    End If
    FormatVesselNo = Trim$(CStr(v))
End Function

Public Function CheckApacBrokerVessel1(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacBrokerVessel1 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacBrokerVessel1 = "REFER"
        Case cAmount > cLimit
            CheckApacBrokerVessel1 = "REVIEW"
        Case Else
            CheckApacBrokerVessel1 = "OK"
    End Select
End Function

Private Function LoadApacBrokerVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_BROKER_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacBrokerVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadApacBrokerVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacBrokerVessel", Err.Number, Err.Description
    LoadApacBrokerVessel = False
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckApacBrokerVessel82(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacBrokerVessel82 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacBrokerVessel82 = "REFER"
        Case cAmount > cLimit
            CheckApacBrokerVessel82 = "REVIEW"
        Case Else
            CheckApacBrokerVessel82 = "OK"
    End Select
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Private Function LoadApacBrokerVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_BROKER_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacBrokerVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadApacBrokerVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacBrokerVessel2", Err.Number, Err.Description
    LoadApacBrokerVessel2 = False
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckApacBrokerVessel27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacBrokerVessel27 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacBrokerVessel27 = "REFER"
        Case cAmount > cLimit
            CheckApacBrokerVessel27 = "REVIEW"
        Case Else
            CheckApacBrokerVessel27 = "OK"
    End Select
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Private Function LoadApacBrokerVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_BROKER_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacBrokerVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadApacBrokerVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacBrokerVessel3", Err.Number, Err.Description
    LoadApacBrokerVessel3 = False
End Function

Public Function FormatDeductibleAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount2 = ""
        Exit Function
    End If
    FormatDeductibleAmount2 = Format$(CCur(v), "#,##0.00")
End Function

