# Emea1Project Reserve

Finance reconciles the emea1project reserve totals against the ledger at the end of each period.
The emea1project reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 12 |
| status code | code | 3 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| settlement date | date | 8 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| vessel name | str | 40 |

Owner: Finance team.
