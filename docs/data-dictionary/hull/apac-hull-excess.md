# Apac Hull Excess

Finance reconciles the apac hull excess totals against the ledger at the end of each period.
Every change to a apac hull excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 10 |
| contact email | str | 80 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Underwriting team.
