# Iberia Reinsurance Port

Finance reconciles the iberia reinsurance port totals against the ledger at the end of each period.
The iberia reinsurance port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 10 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| created by | str | 12 |
| created ts | ts | 26 |
| sum insured | dec | 15 |

Owner: Claims team.
