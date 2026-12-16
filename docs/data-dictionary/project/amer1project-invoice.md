# Amer1Project Invoice

Finance reconciles the amer1project invoice totals against the ledger at the end of each period.
The amer1project invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 10 |
| tax amount | dec | 13 |
| status code | code | 3 |
| country code | code | 2 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |

Owner: Claims team.
