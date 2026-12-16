# Levant Storage Vessel

Underwriting authority limits apply to the levant storage vessel; amounts above the limit go to a referral queue.
The nightly batch picks up open levant storage vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 12 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| status code | code | 3 |
| insured name | str | 60 |
| port of loading | str | 5 |

Owner: Claims team.
