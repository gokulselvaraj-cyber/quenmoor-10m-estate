# Gulf1Liability Route

Every change to a gulf1liability route is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1liability route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 10 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
