Attribute VB_Name = "modApacReinsuranceVessel"
Option Explicit

' Module modApacReinsuranceVessel - shared helpers for apac reinsurance vessel

Private Const MAX_APAC_REINSURANCE_VES As Long = 1000
Private m_VesselNo As String
Private m_ReinsuranceRef As String
Private m_Quantity As String
Private m_SumInsured As String
Private m_GrossWeightKg As String
Private m_VesselName As String
Private m_PortOfLoading As String
Private m_TreatyRef As String

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadApacReinsuranceVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadApacReinsuranceVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceVessel", Err.Number, Err.Description
    LoadApacReinsuranceVessel = False
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function CheckApacReinsuranceVessel96(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceVessel96 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacReinsuranceVessel96 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceVessel96 = "REVIEW"
        Case Else
            CheckApacReinsuranceVessel96 = "OK"
    End Select
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function CheckApacReinsuranceVessel88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceVessel88 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacReinsuranceVessel88 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceVessel88 = "REVIEW"
        Case Else
            CheckApacReinsuranceVessel88 = "OK"
    End Select
End Function

