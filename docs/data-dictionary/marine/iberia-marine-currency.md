# Iberia Marine Currency

Every change to a iberia marine currency is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia marine currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| marine ref | str | 10 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| line count | int | 5 |

Owner: Finance team.
