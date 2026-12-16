# Gulf Fleet Condition

Underwriting authority limits apply to the gulf fleet condition; amounts above the limit go to a referral queue.
Every change to a gulf fleet condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| fleet ref | str | 16 |
| expiry date | date | 8 |
| status code | code | 3 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| country code | code | 2 |
| insured name | str | 60 |
| broker ref | str | 14 |
| effective date | date | 8 |
| priority | int | 3 |

Owner: Finance team.
