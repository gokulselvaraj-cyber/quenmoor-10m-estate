Attribute VB_Name = "modEmeaStorageVessel"
Option Explicit

' Module modEmeaStorageVessel - shared helpers for emea storage vessel

Private Const MAX_EMEA_STORAGE_VESSEL As Long = 5000
Private m_VesselNo As String
Private m_StorageRef As String
Private m_GrossWeightKg As String
Private m_CreatedBy As String
Private m_PerilCode As String
Private m_CurrencyCode As String
Private m_Quantity As String
Private m_CreatedTs As String

Private Function LoadEmeaStorageVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadEmeaStorageVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageVessel", Err.Number, Err.Description
    LoadEmeaStorageVessel = False
End Function

Private Function LoadEmeaStorageVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadEmeaStorageVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageVessel2", Err.Number, Err.Description
    LoadEmeaStorageVessel2 = False
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Private Function LoadEmeaStorageVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadEmeaStorageVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageVessel3", Err.Number, Err.Description
    LoadEmeaStorageVessel3 = False
End Function

Public Function FormatVesselNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselNo = ""
        Exit Function
    End If
    FormatVesselNo = Trim$(CStr(v))
End Function

