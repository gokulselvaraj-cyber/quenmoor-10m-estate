# Apac Storage Quote

The apac storage quote is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac storage quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 16 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| sum insured | dec | 15 |

Owner: Operations team.
