Attribute VB_Name = "modAmerTransitVessel"
Option Explicit

' Module modAmerTransitVessel - shared helpers for amer transit vessel

Private Const MAX_AMER_TRANSIT_VESSEL As Long = 20000
Private m_VesselNo As String
Private m_TransitRef As String
Private m_VoyageRef As String
Private m_DeductibleAmount As String
Private m_CreatedTs As String
Private m_Priority As String
Private m_CancelledFlag As String
Private m_VesselName As String

Private Function LoadAmerTransitVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadAmerTransitVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitVessel", Err.Number, Err.Description
    LoadAmerTransitVessel = False
End Function

Private Function LoadAmerTransitVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadAmerTransitVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitVessel2", Err.Number, Err.Description
    LoadAmerTransitVessel2 = False
End Function

Private Function LoadAmerTransitVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadAmerTransitVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitVessel3", Err.Number, Err.Description
    LoadAmerTransitVessel3 = False
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef2 = ""
        Exit Function
    End If
    FormatSurveyorRef2 = Trim$(CStr(v))
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function CheckAmerTransitVessel95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerTransitVessel95 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerTransitVessel95 = "REFER"
        Case cAmount > cLimit
            CheckAmerTransitVessel95 = "REVIEW"
        Case Else
            CheckAmerTransitVessel95 = "OK"
    End Select
End Function

Private Function LoadAmerTransitVessel4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitVessel4 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadAmerTransitVessel4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitVessel4", Err.Number, Err.Description
    LoadAmerTransitVessel4 = False
End Function

Private Function LoadAmerTransitVessel5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitVessel5 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadAmerTransitVessel5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitVessel5", Err.Number, Err.Description
    LoadAmerTransitVessel5 = False
End Function

Public Function FormatTreatyRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef2 = ""
        Exit Function
    End If
    FormatTreatyRef2 = Trim$(CStr(v))
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatVesselNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselNo = ""
        Exit Function
    End If
    FormatVesselNo = Trim$(CStr(v))
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCancelledFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag2 = ""
        Exit Function
    End If
    FormatCancelledFlag2 = Trim$(CStr(v))
End Function

