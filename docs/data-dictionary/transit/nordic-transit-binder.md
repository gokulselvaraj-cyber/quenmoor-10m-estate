# Nordic Transit Binder

The nordic transit binder is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic transit binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 16 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| status code | code | 3 |

Owner: Reinsurance team.
