# Emea2Storage Coverage

Underwriting authority limits apply to the emea2storage coverage; amounts above the limit go to a referral queue.
Finance reconciles the emea2storage coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 10 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| container count | int | 5 |
| line count | int | 5 |
| country code | code | 2 |
| status code | code | 3 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
