# Iberia Marine Retrocession

Finance reconciles the iberia marine retrocession totals against the ledger at the end of each period.
Every change to a iberia marine retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 12 |
| quantity | int | 9 |
| created ts | ts | 26 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| status code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Claims team.
