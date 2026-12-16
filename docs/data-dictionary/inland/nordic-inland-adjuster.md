# Nordic Inland Adjuster

Finance reconciles the nordic inland adjuster totals against the ledger at the end of each period.
Every change to a nordic inland adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 10 |
| quantity | int | 9 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |

Owner: Claims team.
