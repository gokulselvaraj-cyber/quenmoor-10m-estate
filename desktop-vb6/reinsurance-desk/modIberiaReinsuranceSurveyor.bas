Attribute VB_Name = "modIberiaReinsuranceSurveyor"
Option Explicit

' Module modIberiaReinsuranceSurveyor - shared helpers for iberia reinsurance surveyor

Private Const MAX_IBERIA_REINSURANCE_S As Long = 5000
Private m_SurveyorNo As String
Private m_ReinsuranceRef As String
Private m_StatusCode As String
Private m_Remarks As String
Private m_VoyageRef As String
Private m_VesselName As String
Private m_BrokerRef As String
Private m_CancelledFlag As String

Public Function CheckIberiaReinsuranceSurveyor7(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsuranceSurveyor7 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaReinsuranceSurveyor7 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsuranceSurveyor7 = "REVIEW"
        Case Else
            CheckIberiaReinsuranceSurveyor7 = "OK"
    End Select
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function CheckIberiaReinsuranceSurveyor68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsuranceSurveyor68 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaReinsuranceSurveyor68 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsuranceSurveyor68 = "REVIEW"
        Case Else
            CheckIberiaReinsuranceSurveyor68 = "OK"
    End Select
End Function

Private Function LoadIberiaReinsuranceSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaReinsuranceSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadIberiaReinsuranceSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaReinsuranceSurveyor", Err.Number, Err.Description
    LoadIberiaReinsuranceSurveyor = False
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Private Function LoadIberiaReinsuranceSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaReinsuranceSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadIberiaReinsuranceSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaReinsuranceSurveyor2", Err.Number, Err.Description
    LoadIberiaReinsuranceSurveyor2 = False
End Function

Private Function LoadIberiaReinsuranceSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaReinsuranceSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadIberiaReinsuranceSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaReinsuranceSurveyor3", Err.Number, Err.Description
    LoadIberiaReinsuranceSurveyor3 = False
End Function

