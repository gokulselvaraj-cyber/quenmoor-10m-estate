# Baltic Broker Settlement

Finance reconciles the baltic broker settlement totals against the ledger at the end of each period.
The baltic broker settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 12 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| status code | code | 3 |
| priority | int | 3 |
| created by | str | 12 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| net amount | dec | 15 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |

Owner: Reinsurance team.
