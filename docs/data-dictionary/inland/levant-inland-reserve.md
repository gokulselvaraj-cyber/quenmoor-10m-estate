# Levant Inland Reserve

The nightly batch picks up open levant inland reserve records and carries them into the bordereau extract.
Finance reconciles the levant inland reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 16 |
| currency code | code | 3 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |

Owner: Reinsurance team.
