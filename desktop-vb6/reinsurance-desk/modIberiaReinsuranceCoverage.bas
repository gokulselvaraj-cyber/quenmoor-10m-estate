Attribute VB_Name = "modIberiaReinsuranceCoverage"
Option Explicit

' Module modIberiaReinsuranceCoverage - shared helpers for iberia reinsurance coverage

Private Const MAX_IBERIA_REINSURANCE_C As Long = 500
Private m_CoverageNo As String
Private m_ReinsuranceRef As String
Private m_Remarks As String
Private m_Priority As String
Private m_ContainerCount As String
Private m_Quantity As String
Private m_GrossWeightKg As String
Private m_NetAmount As String

Public Function CheckIberiaReinsuranceCoverage83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsuranceCoverage83 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaReinsuranceCoverage83 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsuranceCoverage83 = "REVIEW"
        Case Else
            CheckIberiaReinsuranceCoverage83 = "OK"
    End Select
End Function

Private Function LoadIberiaReinsuranceCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_REINSURANCE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaReinsuranceCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadIberiaReinsuranceCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaReinsuranceCoverage", Err.Number, Err.Description
    LoadIberiaReinsuranceCoverage = False
End Function

Private Function LoadIberiaReinsuranceCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_REINSURANCE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaReinsuranceCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadIberiaReinsuranceCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaReinsuranceCoverage2", Err.Number, Err.Description
    LoadIberiaReinsuranceCoverage2 = False
End Function

Private Function LoadIberiaReinsuranceCoverage3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_REINSURANCE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaReinsuranceCoverage3 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadIberiaReinsuranceCoverage3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaReinsuranceCoverage3", Err.Number, Err.Description
    LoadIberiaReinsuranceCoverage3 = False
End Function

