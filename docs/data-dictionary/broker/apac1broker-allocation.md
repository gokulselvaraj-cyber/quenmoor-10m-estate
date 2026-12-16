# Apac1Broker Allocation

Finance reconciles the apac1broker allocation totals against the ledger at the end of each period.
The apac1broker allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 10 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| container count | int | 5 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
