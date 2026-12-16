# Iberia Offshore Insured

Every change to a iberia offshore insured is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia offshore insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 16 |
| treaty ref | str | 12 |
| status code | code | 3 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| remarks | str | 120 |
| created by | str | 12 |
| insured name | str | 60 |
| currency code | code | 3 |

Owner: Finance team.
