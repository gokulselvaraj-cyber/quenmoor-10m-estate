# Nordic Storage Insured

The nordic storage insured is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic storage insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 10 |
| cargo class | code | 4 |
| country code | code | 2 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| tax amount | dec | 13 |

Owner: Claims team.
