# Project Audit

Underwriting authority limits apply to the project audit; amounts above the limit go to a referral queue.
Every change to a project audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 16 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| contact email | str | 80 |

Owner: Operations team.
