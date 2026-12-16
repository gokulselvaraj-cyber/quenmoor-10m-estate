# Nordic1Cargo Referral

Finance reconciles the nordic1cargo referral totals against the ledger at the end of each period.
Every change to a nordic1cargo referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 10 |
| insured name | str | 60 |
| created ts | ts | 26 |
| country code | code | 2 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| created by | str | 12 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| settlement date | date | 8 |

Owner: Finance team.
