# Emea Marine Policy

Underwriting authority limits apply to the emea marine policy; amounts above the limit go to a referral queue.
Every change to a emea marine policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 12 |
| contact email | str | 80 |
| country code | code | 2 |
| priority | int | 3 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| created by | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |

Owner: Operations team.
