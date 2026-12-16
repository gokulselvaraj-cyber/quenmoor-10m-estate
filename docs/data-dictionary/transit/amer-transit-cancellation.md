# Amer Transit Cancellation

Every change to a amer transit cancellation is written to the audit table with the user id and a timestamp.
Every change to a amer transit cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 12 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| quantity | int | 9 |
| line count | int | 5 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Operations team.
