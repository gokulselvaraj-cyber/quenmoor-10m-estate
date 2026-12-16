# Nordic Storage Reserve

Underwriting authority limits apply to the nordic storage reserve; amounts above the limit go to a referral queue.
The nordic storage reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 12 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| currency code | code | 3 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| cargo class | code | 4 |

Owner: Reinsurance team.
