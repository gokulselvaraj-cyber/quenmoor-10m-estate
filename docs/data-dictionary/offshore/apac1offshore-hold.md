# Apac1Offshore Hold

Finance reconciles the apac1offshore hold totals against the ledger at the end of each period.
The apac1offshore hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| offshore ref | str | 16 |
| country code | code | 2 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| container count | int | 5 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| peril code | code | 4 |

Owner: Operations team.
