# Iberia Cargo Commission

The iberia cargo commission is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia cargo commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 16 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| country code | code | 2 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| net amount | dec | 15 |

Owner: Reinsurance team.
