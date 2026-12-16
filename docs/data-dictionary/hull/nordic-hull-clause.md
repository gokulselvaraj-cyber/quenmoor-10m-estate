# Nordic Hull Clause

Underwriting authority limits apply to the nordic hull clause; amounts above the limit go to a referral queue.
Finance reconciles the nordic hull clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| line count | int | 5 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| priority | int | 3 |

Owner: Underwriting team.
