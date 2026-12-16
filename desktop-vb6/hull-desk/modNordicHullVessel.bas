Attribute VB_Name = "modNordicHullVessel"
Option Explicit

' Module modNordicHullVessel - shared helpers for nordic hull vessel

Private Const MAX_NORDIC_HULL_VESSEL As Long = 500
Private m_VesselNo As String
Private m_HullRef As String
Private m_SettlementDate As String
Private m_TreatyRef As String
Private m_ExpiryDate As String
Private m_ApprovedFlag As String
Private m_Priority As String
Private m_NetAmount As String

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Private Function LoadNordicHullVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadNordicHullVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullVessel", Err.Number, Err.Description
    LoadNordicHullVessel = False
End Function

Public Function FormatVesselNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselNo = ""
        Exit Function
    End If
    FormatVesselNo = Trim$(CStr(v))
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Private Function LoadNordicHullVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadNordicHullVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullVessel2", Err.Number, Err.Description
    LoadNordicHullVessel2 = False
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function FormatVesselNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselNo2 = ""
        Exit Function
    End If
    FormatVesselNo2 = Trim$(CStr(v))
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function CheckNordicHullVessel79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullVessel79 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicHullVessel79 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullVessel79 = "REVIEW"
        Case Else
            CheckNordicHullVessel79 = "OK"
    End Select
End Function

Public Function CheckNordicHullVessel48(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullVessel48 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicHullVessel48 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullVessel48 = "REVIEW"
        Case Else
            CheckNordicHullVessel48 = "OK"
    End Select
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicHullVessel31(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullVessel31 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicHullVessel31 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullVessel31 = "REVIEW"
        Case Else
            CheckNordicHullVessel31 = "OK"
    End Select
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadNordicHullVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadNordicHullVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullVessel3", Err.Number, Err.Description
    LoadNordicHullVessel3 = False
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function CheckNordicHullVessel71(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullVessel71 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicHullVessel71 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullVessel71 = "REVIEW"
        Case Else
            CheckNordicHullVessel71 = "OK"
    End Select
End Function

