# Emea1Offshore Retrocession

Every change to a emea1offshore retrocession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1offshore retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| offshore ref | str | 12 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| country code | code | 2 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| cargo class | code | 4 |
| remarks | str | 120 |
| created by | str | 12 |

Owner: Operations team.
