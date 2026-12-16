# Levant Transit Retrocession

Every change to a levant transit retrocession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant transit retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 16 |
| priority | int | 3 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| status code | code | 3 |
| country code | code | 2 |
| port of discharge | str | 5 |
| broker ref | str | 14 |

Owner: Finance team.
