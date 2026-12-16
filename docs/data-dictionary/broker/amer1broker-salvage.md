# Amer1Broker Salvage

The amer1broker salvage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1broker salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 16 |
| approved flag | bool | 1 |
| container count | int | 5 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| port of loading | str | 5 |

Owner: Reinsurance team.
