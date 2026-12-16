# Iberia Offshore Statement

The iberia offshore statement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia offshore statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 16 |
| effective date | date | 8 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| container count | int | 5 |

Owner: Operations team.
