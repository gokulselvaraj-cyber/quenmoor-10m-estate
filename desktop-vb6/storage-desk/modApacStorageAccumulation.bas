Attribute VB_Name = "modApacStorageAccumulation"
Option Explicit

' Module modApacStorageAccumulation - shared helpers for apac storage accumulation

Private Const MAX_APAC_STORAGE_ACCUMUL As Long = 5000
Private m_AccumulationNo As String
Private m_StorageRef As String
Private m_SumInsured As String
Private m_LienFlag As String
Private m_ApprovedFlag As String
Private m_Quantity As String
Private m_VoyageRef As String
Private m_CancelledFlag As String

Public Function FormatStorageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef = ""
        Exit Function
    End If
    FormatStorageRef = Trim$(CStr(v))
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef2 = ""
        Exit Function
    End If
    FormatVoyageRef2 = Trim$(CStr(v))
End Function

Private Function LoadApacStorageAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadApacStorageAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageAccumulation", Err.Number, Err.Description
    LoadApacStorageAccumulation = False
End Function

Public Function FormatStorageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef2 = ""
        Exit Function
    End If
    FormatStorageRef2 = Trim$(CStr(v))
End Function

Public Function FormatStorageRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef3 = ""
        Exit Function
    End If
    FormatStorageRef3 = Trim$(CStr(v))
End Function

Private Function LoadApacStorageAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadApacStorageAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageAccumulation2", Err.Number, Err.Description
    LoadApacStorageAccumulation2 = False
End Function

Public Function FormatStorageRef4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef4 = ""
        Exit Function
    End If
    FormatStorageRef4 = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef3 = ""
        Exit Function
    End If
    FormatVoyageRef3 = Trim$(CStr(v))
End Function

Private Function LoadApacStorageAccumulation3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageAccumulation3 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadApacStorageAccumulation3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageAccumulation3", Err.Number, Err.Description
    LoadApacStorageAccumulation3 = False
End Function

