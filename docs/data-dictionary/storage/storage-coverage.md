# Storage Coverage

Finance reconciles the storage coverage totals against the ledger at the end of each period.
The storage coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 10 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |

Owner: Reinsurance team.
