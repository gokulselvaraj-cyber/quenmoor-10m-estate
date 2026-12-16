# Apac Broker Cancellation

Every change to a apac broker cancellation is written to the audit table with the user id and a timestamp.
Every change to a apac broker cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| insured name | str | 60 |

Owner: Underwriting team.
