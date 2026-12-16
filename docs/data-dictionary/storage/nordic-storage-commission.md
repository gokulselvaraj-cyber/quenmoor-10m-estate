# Nordic Storage Commission

The nordic storage commission is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic storage commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 16 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| status code | code | 3 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |

Owner: Operations team.
