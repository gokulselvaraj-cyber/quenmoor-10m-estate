# Offshore Lineslip

The offshore lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the offshore lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 10 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| line count | int | 5 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| container count | int | 5 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Underwriting team.
