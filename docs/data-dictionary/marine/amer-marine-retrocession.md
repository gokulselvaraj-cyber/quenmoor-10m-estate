# Amer Marine Retrocession

Every change to a amer marine retrocession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer marine retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 16 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| approved flag | bool | 1 |

Owner: Operations team.
