# Gulf1Reinsurance Policy

Every change to a gulf1reinsurance policy is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1reinsurance policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 16 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| created by | str | 12 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |

Owner: Claims team.
