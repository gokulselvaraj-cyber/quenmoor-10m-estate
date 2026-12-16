# Amer Inland Claim

Finance reconciles the amer inland claim totals against the ledger at the end of each period.
Every change to a amer inland claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 12 |
| settlement date | date | 8 |
| line count | int | 5 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| priority | int | 3 |
| cargo class | code | 4 |

Owner: Finance team.
