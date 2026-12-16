Attribute VB_Name = "modIberiaLiabilityVessel"
Option Explicit

' Module modIberiaLiabilityVessel - shared helpers for iberia liability vessel

Private Const MAX_IBERIA_LIABILITY_VES As Long = 5000
Private m_VesselNo As String
Private m_LiabilityRef As String
Private m_InsuredName As String
Private m_LineCount As String
Private m_NetAmount As String
Private m_CreatedTs As String
Private m_PerilCode As String
Private m_Remarks As String

Public Function CheckIberiaLiabilityVessel83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityVessel83 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaLiabilityVessel83 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityVessel83 = "REVIEW"
        Case Else
            CheckIberiaLiabilityVessel83 = "OK"
    End Select
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Private Function LoadIberiaLiabilityVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadIberiaLiabilityVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityVessel", Err.Number, Err.Description
    LoadIberiaLiabilityVessel = False
End Function

Public Function FormatLineCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount2 = ""
        Exit Function
    End If
    FormatLineCount2 = Trim$(CStr(v))
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

