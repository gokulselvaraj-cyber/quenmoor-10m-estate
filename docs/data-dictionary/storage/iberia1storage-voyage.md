# Iberia1Storage Voyage

Every change to a iberia1storage voyage is written to the audit table with the user id and a timestamp.
Every change to a iberia1storage voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 16 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| remarks | str | 120 |
| created by | str | 12 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| insured name | str | 60 |
| settlement date | date | 8 |

Owner: Claims team.
