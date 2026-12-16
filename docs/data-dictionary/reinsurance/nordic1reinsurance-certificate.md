# Nordic1Reinsurance Certificate

The nordic1reinsurance certificate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1reinsurance certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| approved flag | bool | 1 |
| created by | str | 12 |
| voyage ref | str | 16 |
| container count | int | 5 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| broker ref | str | 14 |

Owner: Operations team.
