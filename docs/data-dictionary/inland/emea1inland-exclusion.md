# Emea1Inland Exclusion

Finance reconciles the emea1inland exclusion totals against the ledger at the end of each period.
The emea1inland exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 10 |
| net amount | dec | 15 |
| priority | int | 3 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| country code | code | 2 |
| container count | int | 5 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |

Owner: Finance team.
