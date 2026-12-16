# Levant2Offshore Retrocession

Every change to a levant2offshore retrocession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2offshore retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| offshore ref | str | 16 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| country code | code | 2 |
| settlement date | date | 8 |
| effective date | date | 8 |
| expiry date | date | 8 |

Owner: Reinsurance team.
