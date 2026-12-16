# Iberia Inland Premium

The iberia inland premium is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia inland premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 16 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| container count | int | 5 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| cargo class | code | 4 |
| created by | str | 12 |

Owner: Claims team.
