# Emea1Storage Renewal

Finance reconciles the emea1storage renewal totals against the ledger at the end of each period.
The emea1storage renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 10 |
| contact email | str | 80 |
| vessel name | str | 40 |
| remarks | str | 120 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| status code | code | 3 |
| created by | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |

Owner: Underwriting team.
