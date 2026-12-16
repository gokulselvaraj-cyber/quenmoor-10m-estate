# Levant2Cargo Port

Underwriting authority limits apply to the levant2cargo port; amounts above the limit go to a referral queue.
The levant2cargo port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| remarks | str | 120 |
| settlement date | date | 8 |
| priority | int | 3 |
| tax amount | dec | 13 |
| country code | code | 2 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |

Owner: Finance team.
