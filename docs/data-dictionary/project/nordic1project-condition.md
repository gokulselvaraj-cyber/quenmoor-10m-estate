# Nordic1Project Condition

Every change to a nordic1project condition is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1project condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 12 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| insured name | str | 60 |

Owner: Underwriting team.
