# Iberia1Inland Currency

Finance reconciles the iberia1inland currency totals against the ledger at the end of each period.
Every change to a iberia1inland currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| inland ref | str | 12 |
| country code | code | 2 |
| vessel name | str | 40 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| created by | str | 12 |
| settlement date | date | 8 |

Owner: Finance team.
