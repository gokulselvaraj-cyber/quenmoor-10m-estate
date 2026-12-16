# Nordic Hull Condition

The nordic hull condition is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic hull condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 12 |
| insured name | str | 60 |
| priority | int | 3 |
| created by | str | 12 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| container count | int | 5 |
| expiry date | date | 8 |

Owner: Finance team.
