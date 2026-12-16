# Iberia1Offshore Lineslip

Finance reconciles the iberia1offshore lineslip totals against the ledger at the end of each period.
The iberia1offshore lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 10 |
| peril code | code | 4 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| container count | int | 5 |
| country code | code | 2 |

Owner: Claims team.
