# Apac Fleet Statement

Every change to a apac fleet statement is written to the audit table with the user id and a timestamp.
Finance reconciles the apac fleet statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 12 |
| status code | code | 3 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| effective date | date | 8 |
| created by | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| line count | int | 5 |
| priority | int | 3 |

Owner: Operations team.
