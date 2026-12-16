Attribute VB_Name = "modIberiaReinsuranceVessel"
Option Explicit

' Module modIberiaReinsuranceVessel - shared helpers for iberia reinsurance vessel

Private Const MAX_IBERIA_REINSURANCE_V As Long = 500
Private m_VesselNo As String
Private m_ReinsuranceRef As String
Private m_UpdatedTs As String
Private m_NetAmount As String
Private m_LineCount As String
Private m_ReserveAmount As String
Private m_ContactEmail As String
Private m_LienFlag As String

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatContactEmail2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail2 = ""
        Exit Function
    End If
    FormatContactEmail2 = Trim$(CStr(v))
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadIberiaReinsuranceVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_REINSURANCE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaReinsuranceVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadIberiaReinsuranceVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaReinsuranceVessel", Err.Number, Err.Description
    LoadIberiaReinsuranceVessel = False
End Function

Public Function FormatVesselNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselNo = ""
        Exit Function
    End If
    FormatVesselNo = Trim$(CStr(v))
End Function

Public Function CheckIberiaReinsuranceVessel40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsuranceVessel40 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaReinsuranceVessel40 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsuranceVessel40 = "REVIEW"
        Case Else
            CheckIberiaReinsuranceVessel40 = "OK"
    End Select
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckIberiaReinsuranceVessel26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsuranceVessel26 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaReinsuranceVessel26 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsuranceVessel26 = "REVIEW"
        Case Else
            CheckIberiaReinsuranceVessel26 = "OK"
    End Select
End Function

Private Function LoadIberiaReinsuranceVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_REINSURANCE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaReinsuranceVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadIberiaReinsuranceVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaReinsuranceVessel2", Err.Number, Err.Description
    LoadIberiaReinsuranceVessel2 = False
End Function

Public Function FormatContactEmail3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail3 = ""
        Exit Function
    End If
    FormatContactEmail3 = Trim$(CStr(v))
End Function

Public Function CheckIberiaReinsuranceVessel76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsuranceVessel76 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaReinsuranceVessel76 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsuranceVessel76 = "REVIEW"
        Case Else
            CheckIberiaReinsuranceVessel76 = "OK"
    End Select
End Function

