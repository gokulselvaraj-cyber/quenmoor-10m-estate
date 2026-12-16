# Emea1Offshore Deductible

The emea1offshore deductible is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1offshore deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 10 |
| country code | code | 2 |
| remarks | str | 120 |
| contact email | str | 80 |
| created ts | ts | 26 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| sum insured | dec | 15 |
| settlement date | date | 8 |

Owner: Underwriting team.
