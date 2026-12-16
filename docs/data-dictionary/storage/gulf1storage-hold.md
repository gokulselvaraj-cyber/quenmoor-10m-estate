# Gulf1Storage Hold

Finance reconciles the gulf1storage hold totals against the ledger at the end of each period.
The gulf1storage hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| storage ref | str | 16 |
| peril code | code | 4 |
| created ts | ts | 26 |
| remarks | str | 120 |
| country code | code | 2 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Claims team.
