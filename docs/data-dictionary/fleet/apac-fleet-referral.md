# Apac Fleet Referral

Underwriting authority limits apply to the apac fleet referral; amounts above the limit go to a referral queue.
Every change to a apac fleet referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 10 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| priority | int | 3 |
| container count | int | 5 |
| expiry date | date | 8 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Reinsurance team.
