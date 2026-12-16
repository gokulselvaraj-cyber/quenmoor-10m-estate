# Levant2Liability Lineslip

Underwriting authority limits apply to the levant2liability lineslip; amounts above the limit go to a referral queue.
The levant2liability lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 10 |
| effective date | date | 8 |
| line count | int | 5 |
| peril code | code | 4 |
| status code | code | 3 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| created ts | ts | 26 |

Owner: Reinsurance team.
