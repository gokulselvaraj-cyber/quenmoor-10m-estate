Attribute VB_Name = "modEmeaHullRetrocession"
Option Explicit

' Module modEmeaHullRetrocession - shared helpers for emea hull retrocession

Private Const MAX_EMEA_HULL_RETROCESSI As Long = 500
Private m_RetrocessionNo As String
Private m_HullRef As String
Private m_Priority As String
Private m_SettlementDate As String
Private m_CargoClass As String
Private m_ReserveAmount As String
Private m_PerilCode As String
Private m_GrossWeightKg As String

Private Function LoadEmeaHullRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadEmeaHullRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullRetrocession", Err.Number, Err.Description
    LoadEmeaHullRetrocession = False
End Function

Private Function LoadEmeaHullRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadEmeaHullRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullRetrocession2", Err.Number, Err.Description
    LoadEmeaHullRetrocession2 = False
End Function

Public Function CheckEmeaHullRetrocession72(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullRetrocession72 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaHullRetrocession72 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullRetrocession72 = "REVIEW"
        Case Else
            CheckEmeaHullRetrocession72 = "OK"
    End Select
End Function

Public Function CheckEmeaHullRetrocession43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullRetrocession43 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaHullRetrocession43 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullRetrocession43 = "REVIEW"
        Case Else
            CheckEmeaHullRetrocession43 = "OK"
    End Select
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Public Function CheckEmeaHullRetrocession92(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullRetrocession92 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaHullRetrocession92 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullRetrocession92 = "REVIEW"
        Case Else
            CheckEmeaHullRetrocession92 = "OK"
    End Select
End Function

Private Function LoadEmeaHullRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadEmeaHullRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullRetrocession3", Err.Number, Err.Description
    LoadEmeaHullRetrocession3 = False
End Function

Public Function CheckEmeaHullRetrocession51(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullRetrocession51 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaHullRetrocession51 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullRetrocession51 = "REVIEW"
        Case Else
            CheckEmeaHullRetrocession51 = "OK"
    End Select
End Function

