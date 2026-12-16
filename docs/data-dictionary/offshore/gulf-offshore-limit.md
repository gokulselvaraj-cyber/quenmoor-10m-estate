# Gulf Offshore Limit

The gulf offshore limit is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf offshore limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| offshore ref | str | 16 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |

Owner: Finance team.
