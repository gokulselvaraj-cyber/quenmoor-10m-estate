# Gulf Inland Binder

The gulf inland binder is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf inland binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 16 |
| voyage ref | str | 16 |
| container count | int | 5 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
