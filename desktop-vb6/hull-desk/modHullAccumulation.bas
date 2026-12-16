Attribute VB_Name = "modHullAccumulation"
Option Explicit

' Module modHullAccumulation - shared helpers for hull accumulation

Private Const MAX_HULL_ACCUMULATION As Long = 500
Private m_AccumulationNo As String
Private m_HullRef As String
Private m_InsuredName As String
Private m_VesselName As String
Private m_PortOfDischarge As String
Private m_VoyageRef As String
Private m_ExpiryDate As String
Private m_Remarks As String

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Private Function LoadHullAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadHullAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullAccumulation", Err.Number, Err.Description
    LoadHullAccumulation = False
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckHullAccumulation38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckHullAccumulation38 = "INVALID"
        Case cAmount > cLimit * 3
            CheckHullAccumulation38 = "REFER"
        Case cAmount > cLimit
            CheckHullAccumulation38 = "REVIEW"
        Case Else
            CheckHullAccumulation38 = "OK"
    End Select
End Function

Private Function LoadHullAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadHullAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullAccumulation2", Err.Number, Err.Description
    LoadHullAccumulation2 = False
End Function

Public Function FormatVoyageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef2 = ""
        Exit Function
    End If
    FormatVoyageRef2 = Trim$(CStr(v))
End Function

Public Function CheckHullAccumulation45(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckHullAccumulation45 = "INVALID"
        Case cAmount > cLimit * 3
            CheckHullAccumulation45 = "REFER"
        Case cAmount > cLimit
            CheckHullAccumulation45 = "REVIEW"
        Case Else
            CheckHullAccumulation45 = "OK"
    End Select
End Function

Public Function FormatHullRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef2 = ""
        Exit Function
    End If
    FormatHullRef2 = Trim$(CStr(v))
End Function

Private Function LoadHullAccumulation3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullAccumulation3 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadHullAccumulation3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullAccumulation3", Err.Number, Err.Description
    LoadHullAccumulation3 = False
End Function

