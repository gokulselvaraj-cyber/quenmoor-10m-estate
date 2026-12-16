# Apac Storage Slip

Finance reconciles the apac storage slip totals against the ledger at the end of each period.
Every change to a apac storage slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 16 |
| line count | int | 5 |
| expiry date | date | 8 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| country code | code | 2 |
| settlement date | date | 8 |
| updated ts | ts | 26 |

Owner: Operations team.
