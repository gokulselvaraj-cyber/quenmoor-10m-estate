# Levant2Fleet Limit

Finance reconciles the levant2fleet limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2fleet limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| fleet ref | str | 16 |
| priority | int | 3 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| insured name | str | 60 |

Owner: Finance team.
