# Nordic1Liability Certificate

Underwriting authority limits apply to the nordic1liability certificate; amounts above the limit go to a referral queue.
Every change to a nordic1liability certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 16 |
| country code | code | 2 |
| effective date | date | 8 |
| priority | int | 3 |
| container count | int | 5 |
| currency code | code | 3 |
| port of loading | str | 5 |
| status code | code | 3 |
| remarks | str | 120 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| contact email | str | 80 |

Owner: Operations team.
