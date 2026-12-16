# Apac1Inland Cancellation

Underwriting authority limits apply to the apac1inland cancellation; amounts above the limit go to a referral queue.
Every change to a apac1inland cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 12 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| created by | str | 12 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| container count | int | 5 |

Owner: Underwriting team.
