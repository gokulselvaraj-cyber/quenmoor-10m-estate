# Emea2Inland Referral

Underwriting authority limits apply to the emea2inland referral; amounts above the limit go to a referral queue.
Every change to a emea2inland referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 10 |
| country code | code | 2 |
| remarks | str | 120 |
| container count | int | 5 |
| line count | int | 5 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |

Owner: Operations team.
