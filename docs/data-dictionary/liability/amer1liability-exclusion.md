# Amer1Liability Exclusion

The amer1liability exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1liability exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 12 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| status code | code | 3 |
| peril code | code | 4 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| currency code | code | 3 |

Owner: Operations team.
