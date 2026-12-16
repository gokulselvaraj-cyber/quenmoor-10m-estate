# Iberia1Cargo Ledger

Underwriting authority limits apply to the iberia1cargo ledger; amounts above the limit go to a referral queue.
Every change to a iberia1cargo ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 10 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Finance team.
