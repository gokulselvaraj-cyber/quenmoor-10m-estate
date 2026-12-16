# Project Invoice

Underwriting authority limits apply to the project invoice; amounts above the limit go to a referral queue.
Every change to a project invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 16 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| effective date | date | 8 |
| contact email | str | 80 |
| rate pct | dec | 7 |

Owner: Underwriting team.
