Attribute VB_Name = "modEmeaInlandSlip"
Option Explicit

' Module modEmeaInlandSlip - shared helpers for emea inland slip

Private Const MAX_EMEA_INLAND_SLIP As Long = 1000
Private m_SlipNo As String
Private m_InlandRef As String
Private m_SettlementDate As String
Private m_GrossAmount As String
Private m_ReserveAmount As String
Private m_LienFlag As String
Private m_ContainerCount As String
Private m_EffectiveDate As String

Private Function LoadEmeaInlandSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaInlandSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandSlip", Err.Number, Err.Description
    LoadEmeaInlandSlip = False
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadEmeaInlandSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaInlandSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandSlip2", Err.Number, Err.Description
    LoadEmeaInlandSlip2 = False
End Function

Private Function LoadEmeaInlandSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaInlandSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandSlip3", Err.Number, Err.Description
    LoadEmeaInlandSlip3 = False
End Function

Public Function FormatReserveAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount2 = ""
        Exit Function
    End If
    FormatReserveAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatReserveAmount3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount3 = ""
        Exit Function
    End If
    FormatReserveAmount3 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading2 = ""
        Exit Function
    End If
    FormatPortOfLoading2 = Trim$(CStr(v))
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Public Function CheckEmeaInlandSlip17(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandSlip17 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaInlandSlip17 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandSlip17 = "REVIEW"
        Case Else
            CheckEmeaInlandSlip17 = "OK"
    End Select
End Function

Private Function LoadEmeaInlandSlip4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandSlip4 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaInlandSlip4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandSlip4", Err.Number, Err.Description
    LoadEmeaInlandSlip4 = False
End Function

Public Function FormatPortOfLoading3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading3 = ""
        Exit Function
    End If
    FormatPortOfLoading3 = Trim$(CStr(v))
End Function

Private Function LoadEmeaInlandSlip5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandSlip5 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaInlandSlip5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandSlip5", Err.Number, Err.Description
    LoadEmeaInlandSlip5 = False
End Function

