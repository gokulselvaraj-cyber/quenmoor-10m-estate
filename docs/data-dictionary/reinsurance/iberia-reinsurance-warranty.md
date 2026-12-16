# Iberia Reinsurance Warranty

Finance reconciles the iberia reinsurance warranty totals against the ledger at the end of each period.
Every change to a iberia reinsurance warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| reinsurance ref | str | 16 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| insured name | str | 60 |
| priority | int | 3 |
| net amount | dec | 15 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| quantity | int | 9 |

Owner: Finance team.
