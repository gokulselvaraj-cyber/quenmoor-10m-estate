# Apac1Inland Condition

Underwriting authority limits apply to the apac1inland condition; amounts above the limit go to a referral queue.
Every change to a apac1inland condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 16 |
| created by | str | 12 |
| port of discharge | str | 5 |
| container count | int | 5 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| currency code | code | 3 |

Owner: Underwriting team.
