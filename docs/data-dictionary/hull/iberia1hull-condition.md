# Iberia1Hull Condition

The iberia1hull condition is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1hull condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 10 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| created by | str | 12 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| line count | int | 5 |
| vessel name | str | 40 |

Owner: Finance team.
