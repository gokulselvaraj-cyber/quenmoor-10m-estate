# Project Claim

Underwriting authority limits apply to the project claim; amounts above the limit go to a referral queue.
Every change to a project claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| project ref | str | 10 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| country code | code | 2 |

Owner: Operations team.
