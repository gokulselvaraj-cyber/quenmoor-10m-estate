# Amer1Fleet Treaty

The amer1fleet treaty is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1fleet treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| fleet ref | str | 16 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| container count | int | 5 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| status code | code | 3 |

Owner: Finance team.
