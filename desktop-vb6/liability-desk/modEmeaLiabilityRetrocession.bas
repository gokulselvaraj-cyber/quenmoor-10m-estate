Attribute VB_Name = "modEmeaLiabilityRetrocession"
Option Explicit

' Module modEmeaLiabilityRetrocession - shared helpers for emea liability retrocession

Private Const MAX_EMEA_LIABILITY_RETRO As Long = 1000
Private m_RetrocessionNo As String
Private m_LiabilityRef As String
Private m_PortOfDischarge As String
Private m_Remarks As String
Private m_LienFlag As String
Private m_VoyageRef As String
Private m_CancelledFlag As String
Private m_SumInsured As String

Private Function LoadEmeaLiabilityRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadEmeaLiabilityRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityRetrocession", Err.Number, Err.Description
    LoadEmeaLiabilityRetrocession = False
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckEmeaLiabilityRetrocession4(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityRetrocession4 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaLiabilityRetrocession4 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityRetrocession4 = "REVIEW"
        Case Else
            CheckEmeaLiabilityRetrocession4 = "OK"
    End Select
End Function

Private Function LoadEmeaLiabilityRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadEmeaLiabilityRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityRetrocession2", Err.Number, Err.Description
    LoadEmeaLiabilityRetrocession2 = False
End Function

Private Function LoadEmeaLiabilityRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadEmeaLiabilityRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityRetrocession3", Err.Number, Err.Description
    LoadEmeaLiabilityRetrocession3 = False
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function CheckEmeaLiabilityRetrocession90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityRetrocession90 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaLiabilityRetrocession90 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityRetrocession90 = "REVIEW"
        Case Else
            CheckEmeaLiabilityRetrocession90 = "OK"
    End Select
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatRemarks2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks2 = ""
        Exit Function
    End If
    FormatRemarks2 = Trim$(CStr(v))
End Function

Private Function LoadEmeaLiabilityRetrocession4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityRetrocession4 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadEmeaLiabilityRetrocession4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityRetrocession4", Err.Number, Err.Description
    LoadEmeaLiabilityRetrocession4 = False
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function CheckEmeaLiabilityRetrocession12(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityRetrocession12 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaLiabilityRetrocession12 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityRetrocession12 = "REVIEW"
        Case Else
            CheckEmeaLiabilityRetrocession12 = "OK"
    End Select
End Function

Public Function FormatApprovedFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag2 = ""
        Exit Function
    End If
    FormatApprovedFlag2 = Trim$(CStr(v))
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatVoyageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef2 = ""
        Exit Function
    End If
    FormatVoyageRef2 = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef2 = ""
        Exit Function
    End If
    FormatSurveyorRef2 = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef3 = ""
        Exit Function
    End If
    FormatSurveyorRef3 = Trim$(CStr(v))
End Function

