Attribute VB_Name = "modAmerProjectAccumulation"
Option Explicit

' Module modAmerProjectAccumulation - shared helpers for amer project accumulation

Private Const MAX_AMER_PROJECT_ACCUMUL As Long = 20000
Private m_AccumulationNo As String
Private m_ProjectRef As String
Private m_BrokerRef As String
Private m_TreatyRef As String
Private m_UpdatedTs As String
Private m_NetAmount As String
Private m_ReserveAmount As String
Private m_Remarks As String

Public Function CheckAmerProjectAccumulation96(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectAccumulation96 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerProjectAccumulation96 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectAccumulation96 = "REVIEW"
        Case Else
            CheckAmerProjectAccumulation96 = "OK"
    End Select
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckAmerProjectAccumulation74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectAccumulation74 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerProjectAccumulation74 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectAccumulation74 = "REVIEW"
        Case Else
            CheckAmerProjectAccumulation74 = "OK"
    End Select
End Function

Private Function LoadAmerProjectAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_PROJECT_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerProjectAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadAmerProjectAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerProjectAccumulation", Err.Number, Err.Description
    LoadAmerProjectAccumulation = False
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function FormatProjectRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatProjectRef = ""
        Exit Function
    End If
    FormatProjectRef = Trim$(CStr(v))
End Function

Public Function CheckAmerProjectAccumulation98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectAccumulation98 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerProjectAccumulation98 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectAccumulation98 = "REVIEW"
        Case Else
            CheckAmerProjectAccumulation98 = "OK"
    End Select
End Function

Public Function CheckAmerProjectAccumulation26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectAccumulation26 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerProjectAccumulation26 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectAccumulation26 = "REVIEW"
        Case Else
            CheckAmerProjectAccumulation26 = "OK"
    End Select
End Function

Private Function LoadAmerProjectAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_PROJECT_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerProjectAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadAmerProjectAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerProjectAccumulation2", Err.Number, Err.Description
    LoadAmerProjectAccumulation2 = False
End Function

