# Emea1Project Referral

The emea1project referral is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1project referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| project ref | str | 10 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| created ts | ts | 26 |
| country code | code | 2 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| settlement date | date | 8 |

Owner: Finance team.
