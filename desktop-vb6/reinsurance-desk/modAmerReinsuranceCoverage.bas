Attribute VB_Name = "modAmerReinsuranceCoverage"
Option Explicit

' Module modAmerReinsuranceCoverage - shared helpers for amer reinsurance coverage

Private Const MAX_AMER_REINSURANCE_COV As Long = 500
Private m_CoverageNo As String
Private m_ReinsuranceRef As String
Private m_Remarks As String
Private m_Quantity As String
Private m_TreatyRef As String
Private m_GrossAmount As String
Private m_PerilCode As String
Private m_BrokerRef As String

Private Function LoadAmerReinsuranceCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_REINSURANCE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerReinsuranceCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadAmerReinsuranceCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerReinsuranceCoverage", Err.Number, Err.Description
    LoadAmerReinsuranceCoverage = False
End Function

Private Function LoadAmerReinsuranceCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_REINSURANCE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerReinsuranceCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadAmerReinsuranceCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerReinsuranceCoverage2", Err.Number, Err.Description
    LoadAmerReinsuranceCoverage2 = False
End Function

Private Function LoadAmerReinsuranceCoverage3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_REINSURANCE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerReinsuranceCoverage3 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadAmerReinsuranceCoverage3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerReinsuranceCoverage3", Err.Number, Err.Description
    LoadAmerReinsuranceCoverage3 = False
End Function

Private Function LoadAmerReinsuranceCoverage4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_REINSURANCE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerReinsuranceCoverage4 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadAmerReinsuranceCoverage4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerReinsuranceCoverage4", Err.Number, Err.Description
    LoadAmerReinsuranceCoverage4 = False
End Function

Public Function CheckAmerReinsuranceCoverage5(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceCoverage5 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerReinsuranceCoverage5 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceCoverage5 = "REVIEW"
        Case Else
            CheckAmerReinsuranceCoverage5 = "OK"
    End Select
End Function

Public Function CheckAmerReinsuranceCoverage50(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceCoverage50 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerReinsuranceCoverage50 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceCoverage50 = "REVIEW"
        Case Else
            CheckAmerReinsuranceCoverage50 = "OK"
    End Select
End Function

Public Function CheckAmerReinsuranceCoverage99(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceCoverage99 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerReinsuranceCoverage99 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceCoverage99 = "REVIEW"
        Case Else
            CheckAmerReinsuranceCoverage99 = "OK"
    End Select
End Function

