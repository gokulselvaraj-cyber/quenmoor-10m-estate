# Iberia1Reinsurance Coverage

The iberia1reinsurance coverage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1reinsurance coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |

Owner: Operations team.
