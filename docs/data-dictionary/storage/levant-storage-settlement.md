# Levant Storage Settlement

Finance reconciles the levant storage settlement totals against the ledger at the end of each period.
The levant storage settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 16 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |

Owner: Operations team.
