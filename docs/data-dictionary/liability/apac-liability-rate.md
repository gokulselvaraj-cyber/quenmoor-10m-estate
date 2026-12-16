# Apac Liability Rate

Underwriting authority limits apply to the apac liability rate; amounts above the limit go to a referral queue.
The apac liability rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| settlement date | date | 8 |
| quantity | int | 9 |

Owner: Claims team.
