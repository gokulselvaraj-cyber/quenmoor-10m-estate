# Baltic Fleet Invoice

Finance reconciles the baltic fleet invoice totals against the ledger at the end of each period.
The baltic fleet invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 16 |
| remarks | str | 120 |
| line count | int | 5 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| container count | int | 5 |

Owner: Reinsurance team.
