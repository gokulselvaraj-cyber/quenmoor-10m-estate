# Iberia Inland Retrocession

Underwriting authority limits apply to the iberia inland retrocession; amounts above the limit go to a referral queue.
Every change to a iberia inland retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| country code | code | 2 |
| updated ts | ts | 26 |
| status code | code | 3 |
| voyage ref | str | 16 |
| line count | int | 5 |
| peril code | code | 4 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
