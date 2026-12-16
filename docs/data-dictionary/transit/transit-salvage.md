# Transit Salvage

The transit salvage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the transit salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| transit ref | str | 12 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| container count | int | 5 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
