Attribute VB_Name = "modEmeaHullAccumulation"
Option Explicit

' Module modEmeaHullAccumulation - shared helpers for emea hull accumulation

Private Const MAX_EMEA_HULL_ACCUMULATI As Long = 20000
Private m_AccumulationNo As String
Private m_HullRef As String
Private m_CreatedTs As String
Private m_NetAmount As String
Private m_CreatedBy As String
Private m_UpdatedTs As String
Private m_CargoClass As String
Private m_CountryCode As String

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckEmeaHullAccumulation27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullAccumulation27 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaHullAccumulation27 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullAccumulation27 = "REVIEW"
        Case Else
            CheckEmeaHullAccumulation27 = "OK"
    End Select
End Function

Private Function LoadEmeaHullAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadEmeaHullAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullAccumulation", Err.Number, Err.Description
    LoadEmeaHullAccumulation = False
End Function

Private Function LoadEmeaHullAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadEmeaHullAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullAccumulation2", Err.Number, Err.Description
    LoadEmeaHullAccumulation2 = False
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

