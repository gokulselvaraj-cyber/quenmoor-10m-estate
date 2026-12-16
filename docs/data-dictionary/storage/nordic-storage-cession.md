# Nordic Storage Cession

Finance reconciles the nordic storage cession totals against the ledger at the end of each period.
Every change to a nordic storage cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 10 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| created by | str | 12 |

Owner: Reinsurance team.
