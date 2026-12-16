# Apac1Transit Cancellation

Every change to a apac1transit cancellation is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1transit cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 10 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Operations team.
