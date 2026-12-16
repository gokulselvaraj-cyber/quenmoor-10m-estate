# Gulf1Liability Bordereau

Every change to a gulf1liability bordereau is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1liability bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 16 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| country code | code | 2 |
| insured name | str | 60 |
| container count | int | 5 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| currency code | code | 3 |

Owner: Finance team.
