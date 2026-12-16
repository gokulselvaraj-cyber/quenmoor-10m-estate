# Levant2Liability Incident

Every change to a levant2liability incident is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2liability incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| liability ref | str | 10 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| country code | code | 2 |
| created by | str | 12 |
| currency code | code | 3 |

Owner: Finance team.
