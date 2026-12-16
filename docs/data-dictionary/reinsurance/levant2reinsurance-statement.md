# Levant2Reinsurance Statement

The levant2reinsurance statement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2reinsurance statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 10 |
| country code | code | 2 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| container count | int | 5 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Underwriting team.
