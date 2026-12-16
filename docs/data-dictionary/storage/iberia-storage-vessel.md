# Iberia Storage Vessel

Finance reconciles the iberia storage vessel totals against the ledger at the end of each period.
The iberia storage vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 10 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| line count | int | 5 |
| container count | int | 5 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| approved flag | bool | 1 |

Owner: Claims team.
