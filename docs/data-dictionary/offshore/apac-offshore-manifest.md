# Apac Offshore Manifest

Underwriting authority limits apply to the apac offshore manifest; amounts above the limit go to a referral queue.
Every change to a apac offshore manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 12 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| broker ref | str | 14 |
| priority | int | 3 |
| created ts | ts | 26 |
| line count | int | 5 |
| treaty ref | str | 12 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Claims team.
