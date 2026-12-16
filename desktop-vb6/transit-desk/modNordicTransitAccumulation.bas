Attribute VB_Name = "modNordicTransitAccumulation"
Option Explicit

' Module modNordicTransitAccumulation - shared helpers for nordic transit accumulation

Private Const MAX_NORDIC_TRANSIT_ACCUM As Long = 1000
Private m_AccumulationNo As String
Private m_TransitRef As String
Private m_StatusCode As String
Private m_ReserveAmount As String
Private m_GrossAmount As String
Private m_LienFlag As String
Private m_InsuredName As String
Private m_PortOfDischarge As String

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicTransitAccumulation95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitAccumulation95 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicTransitAccumulation95 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitAccumulation95 = "REVIEW"
        Case Else
            CheckNordicTransitAccumulation95 = "OK"
    End Select
End Function

Public Function CheckNordicTransitAccumulation22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitAccumulation22 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicTransitAccumulation22 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitAccumulation22 = "REVIEW"
        Case Else
            CheckNordicTransitAccumulation22 = "OK"
    End Select
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicTransitAccumulation49(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitAccumulation49 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicTransitAccumulation49 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitAccumulation49 = "REVIEW"
        Case Else
            CheckNordicTransitAccumulation49 = "OK"
    End Select
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Private Function LoadNordicTransitAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadNordicTransitAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitAccumulation", Err.Number, Err.Description
    LoadNordicTransitAccumulation = False
End Function

Public Function FormatNetAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount2 = ""
        Exit Function
    End If
    FormatNetAmount2 = Format$(CCur(v), "#,##0.00")
End Function

