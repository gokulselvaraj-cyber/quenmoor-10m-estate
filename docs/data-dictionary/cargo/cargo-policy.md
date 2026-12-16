# Cargo Policy

Finance reconciles the cargo policy totals against the ledger at the end of each period.
Finance reconciles the cargo policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 16 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
