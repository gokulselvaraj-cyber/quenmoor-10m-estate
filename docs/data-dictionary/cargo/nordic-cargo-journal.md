# Nordic Cargo Journal

Finance reconciles the nordic cargo journal totals against the ledger at the end of each period.
The nordic cargo journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 12 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| priority | int | 3 |
| tax amount | dec | 13 |
| container count | int | 5 |

Owner: Finance team.
