# Iberia Fleet Policy

Finance reconciles the iberia fleet policy totals against the ledger at the end of each period.
The iberia fleet policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| fleet ref | str | 10 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
