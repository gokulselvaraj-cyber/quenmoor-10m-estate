# Amer Liability Lineslip

Underwriting authority limits apply to the amer liability lineslip; amounts above the limit go to a referral queue.
The amer liability lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 12 |
| contact email | str | 80 |
| currency code | code | 3 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| peril code | code | 4 |

Owner: Claims team.
