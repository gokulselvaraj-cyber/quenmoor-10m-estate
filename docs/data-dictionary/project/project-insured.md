# Project Insured

Underwriting authority limits apply to the project insured; amounts above the limit go to a referral queue.
Every change to a project insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 16 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| contact email | str | 80 |

Owner: Underwriting team.
