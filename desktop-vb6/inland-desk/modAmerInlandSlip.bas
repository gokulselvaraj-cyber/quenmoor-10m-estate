Attribute VB_Name = "modAmerInlandSlip"
Option Explicit

' Module modAmerInlandSlip - shared helpers for amer inland slip

Private Const MAX_AMER_INLAND_SLIP As Long = 20000
Private m_SlipNo As String
Private m_InlandRef As String
Private m_ApprovedFlag As String
Private m_CancelledFlag As String
Private m_CountryCode As String
Private m_VesselName As String
Private m_CreatedTs As String
Private m_LienFlag As String

Private Function LoadAmerInlandSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadAmerInlandSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandSlip", Err.Number, Err.Description
    LoadAmerInlandSlip = False
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatSlipNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSlipNo = ""
        Exit Function
    End If
    FormatSlipNo = Trim$(CStr(v))
End Function

Private Function LoadAmerInlandSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadAmerInlandSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandSlip2", Err.Number, Err.Description
    LoadAmerInlandSlip2 = False
End Function

Public Function FormatSettlementDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate2 = ""
        Exit Function
    End If
    FormatSettlementDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckAmerInlandSlip77(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerInlandSlip77 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerInlandSlip77 = "REFER"
        Case cAmount > cLimit
            CheckAmerInlandSlip77 = "REVIEW"
        Case Else
            CheckAmerInlandSlip77 = "OK"
    End Select
End Function

Public Function FormatSlipNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSlipNo2 = ""
        Exit Function
    End If
    FormatSlipNo2 = Trim$(CStr(v))
End Function

Public Function FormatCancelledFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag2 = ""
        Exit Function
    End If
    FormatCancelledFlag2 = Trim$(CStr(v))
End Function

Public Function CheckAmerInlandSlip91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerInlandSlip91 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerInlandSlip91 = "REFER"
        Case cAmount > cLimit
            CheckAmerInlandSlip91 = "REVIEW"
        Case Else
            CheckAmerInlandSlip91 = "OK"
    End Select
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs2 = ""
        Exit Function
    End If
    FormatCreatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

