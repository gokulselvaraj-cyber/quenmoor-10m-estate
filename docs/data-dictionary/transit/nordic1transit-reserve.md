# Nordic1Transit Reserve

Underwriting authority limits apply to the nordic1transit reserve; amounts above the limit go to a referral queue.
The nordic1transit reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 16 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| status code | code | 3 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |

Owner: Claims team.
