# Levant Transit Exposure

Finance reconciles the levant transit exposure totals against the ledger at the end of each period.
Every change to a levant transit exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 12 |
| port of discharge | str | 5 |
| country code | code | 2 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |

Owner: Claims team.
