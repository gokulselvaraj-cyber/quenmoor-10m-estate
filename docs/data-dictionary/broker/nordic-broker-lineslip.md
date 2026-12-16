# Nordic Broker Lineslip

The nordic broker lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic broker lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 10 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| created by | str | 12 |
| rate pct | dec | 7 |
| container count | int | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Claims team.
