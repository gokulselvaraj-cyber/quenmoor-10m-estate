# Apac Reinsurance Container

The apac reinsurance container is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac reinsurance container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 12 |
| treaty ref | str | 12 |
| priority | int | 3 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |
| status code | code | 3 |
| updated ts | ts | 26 |
| port of loading | str | 5 |

Owner: Underwriting team.
