# Baltic1Offshore Adjuster

Finance reconciles the baltic1offshore adjuster totals against the ledger at the end of each period.
The baltic1offshore adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 10 |
| net amount | dec | 15 |
| country code | code | 2 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Operations team.
