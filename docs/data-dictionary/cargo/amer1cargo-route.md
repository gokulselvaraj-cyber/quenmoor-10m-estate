# Amer1Cargo Route

Finance reconciles the amer1cargo route totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1cargo route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 10 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| status code | code | 3 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| line count | int | 5 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
