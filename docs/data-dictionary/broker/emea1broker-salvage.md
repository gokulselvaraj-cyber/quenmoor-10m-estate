# Emea1Broker Salvage

The emea1broker salvage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1broker salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| quantity | int | 9 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| status code | code | 3 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Operations team.
