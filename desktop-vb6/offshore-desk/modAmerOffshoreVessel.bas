Attribute VB_Name = "modAmerOffshoreVessel"
Option Explicit

' Module modAmerOffshoreVessel - shared helpers for amer offshore vessel

Private Const MAX_AMER_OFFSHORE_VESSEL As Long = 5000
Private m_VesselNo As String
Private m_OffshoreRef As String
Private m_GrossAmount As String
Private m_TreatyRef As String
Private m_CountryCode As String
Private m_GrossWeightKg As String
Private m_CancelledFlag As String
Private m_DeductibleAmount As String

Public Function CheckAmerOffshoreVessel66(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreVessel66 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerOffshoreVessel66 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreVessel66 = "REVIEW"
        Case Else
            CheckAmerOffshoreVessel66 = "OK"
    End Select
End Function

Public Function CheckAmerOffshoreVessel98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreVessel98 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerOffshoreVessel98 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreVessel98 = "REVIEW"
        Case Else
            CheckAmerOffshoreVessel98 = "OK"
    End Select
End Function

Public Function FormatVesselNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselNo = ""
        Exit Function
    End If
    FormatVesselNo = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Private Function LoadAmerOffshoreVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadAmerOffshoreVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreVessel", Err.Number, Err.Description
    LoadAmerOffshoreVessel = False
End Function

Private Function LoadAmerOffshoreVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadAmerOffshoreVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreVessel2", Err.Number, Err.Description
    LoadAmerOffshoreVessel2 = False
End Function

Public Function CheckAmerOffshoreVessel54(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreVessel54 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerOffshoreVessel54 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreVessel54 = "REVIEW"
        Case Else
            CheckAmerOffshoreVessel54 = "OK"
    End Select
End Function

Public Function CheckAmerOffshoreVessel95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreVessel95 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerOffshoreVessel95 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreVessel95 = "REVIEW"
        Case Else
            CheckAmerOffshoreVessel95 = "OK"
    End Select
End Function

Public Function FormatVesselNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselNo2 = ""
        Exit Function
    End If
    FormatVesselNo2 = Trim$(CStr(v))
End Function

Public Function FormatVesselNo3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselNo3 = ""
        Exit Function
    End If
    FormatVesselNo3 = Trim$(CStr(v))
End Function

Public Function CheckAmerOffshoreVessel63(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreVessel63 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerOffshoreVessel63 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreVessel63 = "REVIEW"
        Case Else
            CheckAmerOffshoreVessel63 = "OK"
    End Select
End Function

