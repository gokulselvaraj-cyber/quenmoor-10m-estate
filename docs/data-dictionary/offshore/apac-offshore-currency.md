# Apac Offshore Currency

Finance reconciles the apac offshore currency totals against the ledger at the end of each period.
Every change to a apac offshore currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| offshore ref | str | 16 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| port of loading | str | 5 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| container count | int | 5 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| broker ref | str | 14 |
| country code | code | 2 |

Owner: Underwriting team.
