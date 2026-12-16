# Gulf1Storage Lineslip

Every change to a gulf1storage lineslip is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1storage lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 10 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| quantity | int | 9 |
| settlement date | date | 8 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |

Owner: Claims team.
