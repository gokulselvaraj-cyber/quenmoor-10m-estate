# Gulf Transit Incident

Every change to a gulf transit incident is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf transit incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 10 |
| quantity | int | 9 |
| currency code | code | 3 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| container count | int | 5 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |

Owner: Finance team.
