# Nordic1Marine Limit

Finance reconciles the nordic1marine limit totals against the ledger at the end of each period.
Every change to a nordic1marine limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 10 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| sum insured | dec | 15 |

Owner: Finance team.
