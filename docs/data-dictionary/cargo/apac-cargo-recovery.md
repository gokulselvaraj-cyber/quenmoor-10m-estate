# Apac Cargo Recovery

Finance reconciles the apac cargo recovery totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac cargo recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| peril code | code | 4 |
| line count | int | 5 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| priority | int | 3 |
| created ts | ts | 26 |
| insured name | str | 60 |

Owner: Finance team.
