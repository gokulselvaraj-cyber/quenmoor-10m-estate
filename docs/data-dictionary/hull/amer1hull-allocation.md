# Amer1Hull Allocation

Underwriting authority limits apply to the amer1hull allocation; amounts above the limit go to a referral queue.
The amer1hull allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 10 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| insured name | str | 60 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| currency code | code | 3 |

Owner: Finance team.
