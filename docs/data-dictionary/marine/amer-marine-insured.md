# Amer Marine Insured

Every change to a amer marine insured is written to the audit table with the user id and a timestamp.
Finance reconciles the amer marine insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 16 |
| remarks | str | 120 |
| expiry date | date | 8 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| insured name | str | 60 |

Owner: Finance team.
