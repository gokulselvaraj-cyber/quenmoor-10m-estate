# Apac1Cargo Exclusion

Finance reconciles the apac1cargo exclusion totals against the ledger at the end of each period.
Every change to a apac1cargo exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| priority | int | 3 |
| voyage ref | str | 16 |
| broker ref | str | 14 |

Owner: Claims team.
