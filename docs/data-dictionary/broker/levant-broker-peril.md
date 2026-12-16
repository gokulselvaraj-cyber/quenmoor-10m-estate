# Levant Broker Peril

The levant broker peril is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant broker peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| expiry date | date | 8 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| updated ts | ts | 26 |

Owner: Operations team.
