# Iberia Transit Hold

Finance reconciles the iberia transit hold totals against the ledger at the end of each period.
Every change to a iberia transit hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| effective date | date | 8 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| settlement date | date | 8 |
| created by | str | 12 |
| cargo class | code | 4 |

Owner: Claims team.
