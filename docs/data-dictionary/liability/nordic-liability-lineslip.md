# Nordic Liability Lineslip

The nordic liability lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic liability lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| status code | code | 3 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Underwriting team.
