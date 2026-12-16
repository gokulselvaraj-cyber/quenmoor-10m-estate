Attribute VB_Name = "modApacFleetSurveyor"
Option Explicit

' Module modApacFleetSurveyor - shared helpers for apac fleet surveyor

Private Const MAX_APAC_FLEET_SURVEYOR As Long = 1000
Private m_SurveyorNo As String
Private m_FleetRef As String
Private m_CreatedTs As String
Private m_TreatyRef As String
Private m_ContainerCount As String
Private m_CancelledFlag As String
Private m_Quantity As String
Private m_Priority As String

Public Function CheckApacFleetSurveyor87(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetSurveyor87 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacFleetSurveyor87 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetSurveyor87 = "REVIEW"
        Case Else
            CheckApacFleetSurveyor87 = "OK"
    End Select
End Function

Private Function LoadApacFleetSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacFleetSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetSurveyor", Err.Number, Err.Description
    LoadApacFleetSurveyor = False
End Function

Private Function LoadApacFleetSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacFleetSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetSurveyor2", Err.Number, Err.Description
    LoadApacFleetSurveyor2 = False
End Function

Public Function CheckApacFleetSurveyor53(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetSurveyor53 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacFleetSurveyor53 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetSurveyor53 = "REVIEW"
        Case Else
            CheckApacFleetSurveyor53 = "OK"
    End Select
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

