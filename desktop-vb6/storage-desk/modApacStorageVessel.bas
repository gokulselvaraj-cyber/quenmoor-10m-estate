Attribute VB_Name = "modApacStorageVessel"
Option Explicit

' Module modApacStorageVessel - shared helpers for apac storage vessel

Private Const MAX_APAC_STORAGE_VESSEL As Long = 5000
Private m_VesselNo As String
Private m_StorageRef As String
Private m_GrossAmount As String
Private m_PortOfDischarge As String
Private m_PerilCode As String
Private m_GrossWeightKg As String
Private m_LineCount As String
Private m_NetAmount As String

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function CheckApacStorageVessel32(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageVessel32 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacStorageVessel32 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageVessel32 = "REVIEW"
        Case Else
            CheckApacStorageVessel32 = "OK"
    End Select
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatStorageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef = ""
        Exit Function
    End If
    FormatStorageRef = Trim$(CStr(v))
End Function

Private Function LoadApacStorageVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadApacStorageVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageVessel", Err.Number, Err.Description
    LoadApacStorageVessel = False
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

