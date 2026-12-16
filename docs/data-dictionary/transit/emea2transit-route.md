# Emea2Transit Route

Underwriting authority limits apply to the emea2transit route; amounts above the limit go to a referral queue.
Every change to a emea2transit route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 12 |
| created ts | ts | 26 |
| currency code | code | 3 |
| contact email | str | 80 |
| created by | str | 12 |
| priority | int | 3 |
| treaty ref | str | 12 |
| country code | code | 2 |

Owner: Underwriting team.
