Attribute VB_Name = "modGulfInlandVessel"
Option Explicit

' Module modGulfInlandVessel - shared helpers for gulf inland vessel

Private Const MAX_GULF_INLAND_VESSEL As Long = 20000
Private m_VesselNo As String
Private m_InlandRef As String
Private m_CreatedTs As String
Private m_CargoClass As String
Private m_VesselName As String
Private m_VoyageRef As String
Private m_UpdatedTs As String
Private m_SumInsured As String

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Private Function LoadGulfInlandVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_INLAND_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfInlandVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadGulfInlandVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfInlandVessel", Err.Number, Err.Description
    LoadGulfInlandVessel = False
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatUpdatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs2 = ""
        Exit Function
    End If
    FormatUpdatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckGulfInlandVessel43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckGulfInlandVessel43 = "INVALID"
        Case cAmount > cLimit * 3
            CheckGulfInlandVessel43 = "REFER"
        Case cAmount > cLimit
            CheckGulfInlandVessel43 = "REVIEW"
        Case Else
            CheckGulfInlandVessel43 = "OK"
    End Select
End Function

Public Function CheckGulfInlandVessel5(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckGulfInlandVessel5 = "INVALID"
        Case cAmount > cLimit * 2
            CheckGulfInlandVessel5 = "REFER"
        Case cAmount > cLimit
            CheckGulfInlandVessel5 = "REVIEW"
        Case Else
            CheckGulfInlandVessel5 = "OK"
    End Select
End Function

Public Function CheckGulfInlandVessel46(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckGulfInlandVessel46 = "INVALID"
        Case cAmount > cLimit * 2
            CheckGulfInlandVessel46 = "REFER"
        Case cAmount > cLimit
            CheckGulfInlandVessel46 = "REVIEW"
        Case Else
            CheckGulfInlandVessel46 = "OK"
    End Select
End Function

Private Function LoadGulfInlandVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_INLAND_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfInlandVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadGulfInlandVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfInlandVessel2", Err.Number, Err.Description
    LoadGulfInlandVessel2 = False
End Function

Private Function LoadGulfInlandVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_INLAND_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfInlandVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadGulfInlandVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfInlandVessel3", Err.Number, Err.Description
    LoadGulfInlandVessel3 = False
End Function

Public Function FormatInlandRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef = ""
        Exit Function
    End If
    FormatInlandRef = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatInlandRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef2 = ""
        Exit Function
    End If
    FormatInlandRef2 = Trim$(CStr(v))
End Function

Public Function CheckGulfInlandVessel54(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckGulfInlandVessel54 = "INVALID"
        Case cAmount > cLimit * 2
            CheckGulfInlandVessel54 = "REFER"
        Case cAmount > cLimit
            CheckGulfInlandVessel54 = "REVIEW"
        Case Else
            CheckGulfInlandVessel54 = "OK"
    End Select
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatSumInsured2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured2 = ""
        Exit Function
    End If
    FormatSumInsured2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatInlandRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef3 = ""
        Exit Function
    End If
    FormatInlandRef3 = Trim$(CStr(v))
End Function

Private Function LoadGulfInlandVessel4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_INLAND_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfInlandVessel4 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadGulfInlandVessel4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfInlandVessel4", Err.Number, Err.Description
    LoadGulfInlandVessel4 = False
End Function

