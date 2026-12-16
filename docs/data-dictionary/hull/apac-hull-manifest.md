# Apac Hull Manifest

The apac hull manifest is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac hull manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 12 |
| container count | int | 5 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| line count | int | 5 |
| contact email | str | 80 |

Owner: Reinsurance team.
