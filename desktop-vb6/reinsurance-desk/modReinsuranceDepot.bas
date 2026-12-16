Attribute VB_Name = "modReinsuranceDepot"
Option Explicit

' Module modReinsuranceDepot - shared helpers for reinsurance depot

Private Const MAX_REINSURANCE_DEPOT As Long = 1000
Private m_DepotNo As String
Private m_ReinsuranceRef As String
Private m_LienFlag As String
Private m_ReserveAmount As String
Private m_SurveyorRef As String
Private m_PortOfDischarge As String
Private m_PerilCode As String
Private m_NetAmount As String

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadReinsuranceDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadReinsuranceDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceDepot", Err.Number, Err.Description
    LoadReinsuranceDepot = False
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function FormatPerilCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode2 = ""
        Exit Function
    End If
    FormatPerilCode2 = Trim$(CStr(v))
End Function

Public Function CheckReinsuranceDepot30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceDepot30 = "INVALID"
        Case cAmount > cLimit * 2
            CheckReinsuranceDepot30 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceDepot30 = "REVIEW"
        Case Else
            CheckReinsuranceDepot30 = "OK"
    End Select
End Function

Private Function LoadReinsuranceDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadReinsuranceDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceDepot2", Err.Number, Err.Description
    LoadReinsuranceDepot2 = False
End Function

Public Function CheckReinsuranceDepot69(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceDepot69 = "INVALID"
        Case cAmount > cLimit * 2
            CheckReinsuranceDepot69 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceDepot69 = "REVIEW"
        Case Else
            CheckReinsuranceDepot69 = "OK"
    End Select
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

