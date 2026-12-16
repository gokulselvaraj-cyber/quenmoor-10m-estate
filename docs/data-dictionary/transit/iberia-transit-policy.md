# Iberia Transit Policy

Every change to a iberia transit policy is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia transit policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 16 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Claims team.
