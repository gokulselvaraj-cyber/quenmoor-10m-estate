Attribute VB_Name = "modNordicReinsuranceSurveyor"
Option Explicit

' Module modNordicReinsuranceSurveyor - shared helpers for nordic reinsurance surveyor

Private Const MAX_NORDIC_REINSURANCE_S As Long = 20000
Private m_SurveyorNo As String
Private m_ReinsuranceRef As String
Private m_PortOfDischarge As String
Private m_CountryCode As String
Private m_CargoClass As String
Private m_RatePct As String
Private m_BrokerRef As String
Private m_Quantity As String

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Private Function LoadNordicReinsuranceSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicReinsuranceSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceSurveyor", Err.Number, Err.Description
    LoadNordicReinsuranceSurveyor = False
End Function

Public Function FormatBrokerRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef2 = ""
        Exit Function
    End If
    FormatBrokerRef2 = Trim$(CStr(v))
End Function

Private Function LoadNordicReinsuranceSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicReinsuranceSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceSurveyor2", Err.Number, Err.Description
    LoadNordicReinsuranceSurveyor2 = False
End Function

Public Function FormatQuantity2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity2 = ""
        Exit Function
    End If
    FormatQuantity2 = Trim$(CStr(v))
End Function

Private Function LoadNordicReinsuranceSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicReinsuranceSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceSurveyor3", Err.Number, Err.Description
    LoadNordicReinsuranceSurveyor3 = False
End Function

Public Function FormatReinsuranceRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReinsuranceRef = ""
        Exit Function
    End If
    FormatReinsuranceRef = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef3 = ""
        Exit Function
    End If
    FormatBrokerRef3 = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef4 = ""
        Exit Function
    End If
    FormatBrokerRef4 = Trim$(CStr(v))
End Function

Public Function FormatReinsuranceRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReinsuranceRef2 = ""
        Exit Function
    End If
    FormatReinsuranceRef2 = Trim$(CStr(v))
End Function

Private Function LoadNordicReinsuranceSurveyor4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceSurveyor4 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicReinsuranceSurveyor4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceSurveyor4", Err.Number, Err.Description
    LoadNordicReinsuranceSurveyor4 = False
End Function

