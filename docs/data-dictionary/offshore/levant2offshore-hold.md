# Levant2Offshore Hold

The levant2offshore hold is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2offshore hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| offshore ref | str | 10 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Operations team.
