# Apac1Cargo Claim

Finance reconciles the apac1cargo claim totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1cargo claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| cargo ref | str | 12 |
| line count | int | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| priority | int | 3 |
| contact email | str | 80 |

Owner: Finance team.
