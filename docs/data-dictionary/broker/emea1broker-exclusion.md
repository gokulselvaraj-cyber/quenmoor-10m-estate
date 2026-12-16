# Emea1Broker Exclusion

The emea1broker exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1broker exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 10 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| priority | int | 3 |

Owner: Finance team.
