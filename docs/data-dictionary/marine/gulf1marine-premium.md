# Gulf1Marine Premium

The gulf1marine premium is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1marine premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| country code | code | 2 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |

Owner: Operations team.
