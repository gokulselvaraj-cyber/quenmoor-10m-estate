# Nordic Marine Recovery

Underwriting authority limits apply to the nordic marine recovery; amounts above the limit go to a referral queue.
Every change to a nordic marine recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 10 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| insured name | str | 60 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| currency code | code | 3 |
| priority | int | 3 |

Owner: Claims team.
