# Emea Reinsurance Settlement

Finance reconciles the emea reinsurance settlement totals against the ledger at the end of each period.
The emea reinsurance settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 10 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| priority | int | 3 |
| remarks | str | 120 |
| currency code | code | 3 |
| effective date | date | 8 |
| quantity | int | 9 |

Owner: Underwriting team.
