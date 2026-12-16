# Transit Cession

Every change to a transit cession is written to the audit table with the user id and a timestamp.
Finance reconciles the transit cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| transit ref | str | 16 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| priority | int | 3 |

Owner: Reinsurance team.
