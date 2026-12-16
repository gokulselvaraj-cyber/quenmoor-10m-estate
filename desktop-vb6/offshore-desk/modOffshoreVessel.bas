Attribute VB_Name = "modOffshoreVessel"
Option Explicit

' Module modOffshoreVessel - shared helpers for offshore vessel

Private Const MAX_OFFSHORE_VESSEL As Long = 5000
Private m_VesselNo As String
Private m_OffshoreRef As String
Private m_CreatedBy As String
Private m_ApprovedFlag As String
Private m_SettlementDate As String
Private m_PerilCode As String
Private m_UpdatedTs As String
Private m_DeductibleAmount As String

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadOffshoreVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM OFFSHORE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadOffshoreVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadOffshoreVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadOffshoreVessel", Err.Number, Err.Description
    LoadOffshoreVessel = False
End Function

Public Function FormatCreatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs2 = ""
        Exit Function
    End If
    FormatCreatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadOffshoreVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM OFFSHORE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadOffshoreVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadOffshoreVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadOffshoreVessel2", Err.Number, Err.Description
    LoadOffshoreVessel2 = False
End Function

Public Function FormatCreatedTs3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs3 = ""
        Exit Function
    End If
    FormatCreatedTs3 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatVesselNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselNo = ""
        Exit Function
    End If
    FormatVesselNo = Trim$(CStr(v))
End Function

