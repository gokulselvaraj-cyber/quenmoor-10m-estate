# Amer Marine Reserve

The amer marine reserve is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer marine reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 10 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| peril code | code | 4 |
| country code | code | 2 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
