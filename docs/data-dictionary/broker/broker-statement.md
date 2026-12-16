# Broker Statement

Finance reconciles the broker statement totals against the ledger at the end of each period.
The broker statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 16 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |

Owner: Claims team.
