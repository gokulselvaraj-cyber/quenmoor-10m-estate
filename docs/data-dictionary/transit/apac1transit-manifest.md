# Apac1Transit Manifest

Underwriting authority limits apply to the apac1transit manifest; amounts above the limit go to a referral queue.
Every change to a apac1transit manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 10 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |

Owner: Claims team.
