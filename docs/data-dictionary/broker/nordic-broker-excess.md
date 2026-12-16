# Nordic Broker Excess

Finance reconciles the nordic broker excess totals against the ledger at the end of each period.
The nordic broker excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 16 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| contact email | str | 80 |
| quantity | int | 9 |
| currency code | code | 3 |

Owner: Underwriting team.
