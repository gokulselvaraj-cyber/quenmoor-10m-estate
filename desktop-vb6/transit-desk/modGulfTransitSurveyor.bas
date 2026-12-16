Attribute VB_Name = "modGulfTransitSurveyor"
Option Explicit

' Module modGulfTransitSurveyor - shared helpers for gulf transit surveyor

Private Const MAX_GULF_TRANSIT_SURVEYO As Long = 5000
Private m_SurveyorNo As String
Private m_TransitRef As String
Private m_PortOfDischarge As String
Private m_PortOfLoading As String
Private m_CurrencyCode As String
Private m_CargoClass As String
Private m_UpdatedTs As String
Private m_CancelledFlag As String

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Private Function LoadGulfTransitSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_TRANSIT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfTransitSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadGulfTransitSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfTransitSurveyor", Err.Number, Err.Description
    LoadGulfTransitSurveyor = False
End Function

Public Function CheckGulfTransitSurveyor19(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckGulfTransitSurveyor19 = "INVALID"
        Case cAmount > cLimit * 3
            CheckGulfTransitSurveyor19 = "REFER"
        Case cAmount > cLimit
            CheckGulfTransitSurveyor19 = "REVIEW"
        Case Else
            CheckGulfTransitSurveyor19 = "OK"
    End Select
End Function

Private Function LoadGulfTransitSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_TRANSIT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfTransitSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadGulfTransitSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfTransitSurveyor2", Err.Number, Err.Description
    LoadGulfTransitSurveyor2 = False
End Function

Private Function LoadGulfTransitSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_TRANSIT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfTransitSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadGulfTransitSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfTransitSurveyor3", Err.Number, Err.Description
    LoadGulfTransitSurveyor3 = False
End Function

Private Function LoadGulfTransitSurveyor4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_TRANSIT_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfTransitSurveyor4 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadGulfTransitSurveyor4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfTransitSurveyor4", Err.Number, Err.Description
    LoadGulfTransitSurveyor4 = False
End Function

Public Function CheckGulfTransitSurveyor52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckGulfTransitSurveyor52 = "INVALID"
        Case cAmount > cLimit * 3
            CheckGulfTransitSurveyor52 = "REFER"
        Case cAmount > cLimit
            CheckGulfTransitSurveyor52 = "REVIEW"
        Case Else
            CheckGulfTransitSurveyor52 = "OK"
    End Select
End Function

