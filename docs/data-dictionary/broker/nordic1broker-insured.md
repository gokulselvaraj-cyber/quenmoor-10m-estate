# Nordic1Broker Insured

The nordic1broker insured is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1broker insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 12 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| container count | int | 5 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| line count | int | 5 |
| status code | code | 3 |

Owner: Claims team.
