# Iberia1Transit Cancellation

Every change to a iberia1transit cancellation is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1transit cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 16 |
| cargo class | code | 4 |
| contact email | str | 80 |
| container count | int | 5 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| currency code | code | 3 |
| line count | int | 5 |
| net amount | dec | 15 |
| created by | str | 12 |
| insured name | str | 60 |

Owner: Underwriting team.
