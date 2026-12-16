// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Windows DLL entry points for the desktop workbench (loaded by VB6 via Declare).

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <cstring>
#include <string>
#include <cmath>
#include <cstdlib>

namespace {

struct OdbcHandle {
    SQLHENV env = SQL_NULL_HENV;
    SQLHDBC dbc = SQL_NULL_HDBC;
    ~OdbcHandle() {
        if (dbc != SQL_NULL_HDBC) { SQLDisconnect(dbc); SQLFreeHandle(SQL_HANDLE_DBC, dbc); }
        if (env != SQL_NULL_HENV) { SQLFreeHandle(SQL_HANDLE_ENV, env); }
    }
};

bool connect(OdbcHandle& h, const char* dsn) {
    if (!SQL_SUCCEEDED(SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &h.env))) return false;
    SQLSetEnvAttr(h.env, SQL_ATTR_ODBC_VERSION, reinterpret_cast<SQLPOINTER>(SQL_OV_ODBC3), 0);
    if (!SQL_SUCCEEDED(SQLAllocHandle(SQL_HANDLE_DBC, h.env, &h.dbc))) return false;
    return SQL_SUCCEEDED(SQLConnectA(h.dbc, (SQLCHAR*)dsn, SQL_NTS, (SQLCHAR*)"", SQL_NTS, (SQLCHAR*)"", SQL_NTS));
}

// Reads the annual base rate for a class of risk; returns a negative number when no row matches.
double readRate(const char* dsn, const char* riskClass) {
    OdbcHandle h;
    if (!connect(h, dsn)) return -1.0;
    SQLHSTMT st = SQL_NULL_HSTMT;
    SQLAllocHandle(SQL_HANDLE_STMT, h.dbc, &st);
    const char* sql = "SELECT TOP 1 BAND_RATE FROM dbo.HULL_RATE_BAND WHERE VESSEL_CLASS = ? ORDER BY BAND_FROM DESC";
    SQLPrepareA(st, (SQLCHAR*)sql, SQL_NTS);
    SQLBindParameter(st, 1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 16, 0, (SQLPOINTER)riskClass, 0, nullptr);
    double rate = -1.0;
    SQLLEN ind = 0;
    if (SQL_SUCCEEDED(SQLExecute(st)) && SQL_SUCCEEDED(SQLFetch(st))) {
        SQLGetData(st, 1, SQL_C_DOUBLE, &rate, 0, &ind);
    }
    SQLFreeHandle(SQL_HANDLE_STMT, st);
    return rate;
}

}  // namespace

extern "C" __declspec(dllexport) long __stdcall QnmPriceHullQuote(const char* vesselClass, double insuredValue, long termDays, double* premium) {
    if (premium == nullptr) {
        return 1;
    }
    const double rate = readRate(std::getenv("QNM_PRICING_DSN") ? std::getenv("QNM_PRICING_DSN") : "QNMPRICE", vesselClass);
    if (rate < 0.0) {
        return 2;
    }
    const double timeFactor = std::sqrt(static_cast<double>(termDays) / 365.0);
    *premium = std::round(insuredValue * rate * timeFactor * 100.0) / 100.0;
    return 0;
}
