# Amer Inland Bordereau

Every change to a amer inland bordereau is written to the audit table with the user id and a timestamp.
Finance reconciles the amer inland bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| inland ref | str | 12 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| gross amount | dec | 15 |

Owner: Finance team.
