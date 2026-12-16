# Baltic1Storage Lineslip

The baltic1storage lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1storage lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| status code | code | 3 |
| priority | int | 3 |
| broker ref | str | 14 |
| country code | code | 2 |
| net amount | dec | 15 |
| created ts | ts | 26 |

Owner: Claims team.
