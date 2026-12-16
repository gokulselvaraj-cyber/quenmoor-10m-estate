# Nordic1Reinsurance Surveyor

The nordic1reinsurance surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1reinsurance surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 16 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Operations team.
