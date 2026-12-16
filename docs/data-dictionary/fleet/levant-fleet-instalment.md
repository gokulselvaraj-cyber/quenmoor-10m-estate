# Levant Fleet Instalment

Every change to a levant fleet instalment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant fleet instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 10 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| contact email | str | 80 |
| quantity | int | 9 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
