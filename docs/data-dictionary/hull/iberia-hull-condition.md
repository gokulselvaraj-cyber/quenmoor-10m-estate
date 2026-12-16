# Iberia Hull Condition

Underwriting authority limits apply to the iberia hull condition; amounts above the limit go to a referral queue.
The iberia hull condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 12 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| container count | int | 5 |
| created ts | ts | 26 |
| created by | str | 12 |

Owner: Reinsurance team.
