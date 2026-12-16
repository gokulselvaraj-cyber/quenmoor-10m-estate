# Iberia Marine Voyage

Every change to a iberia marine voyage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia marine voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| marine ref | str | 12 |
| country code | code | 2 |
| port of loading | str | 5 |
| priority | int | 3 |
| contact email | str | 80 |
| created ts | ts | 26 |
| status code | code | 3 |
| settlement date | date | 8 |
| lien flag | bool | 1 |

Owner: Underwriting team.
