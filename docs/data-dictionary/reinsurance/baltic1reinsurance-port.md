# Baltic1Reinsurance Port

The baltic1reinsurance port is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1reinsurance port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 16 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| created ts | ts | 26 |
| status code | code | 3 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| remarks | str | 120 |
| quantity | int | 9 |

Owner: Underwriting team.
