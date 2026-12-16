# Emea Marine Invoice

Underwriting authority limits apply to the emea marine invoice; amounts above the limit go to a referral queue.
Every change to a emea marine invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 16 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| vessel name | str | 40 |
| peril code | code | 4 |
| reserve amount | dec | 15 |

Owner: Claims team.
