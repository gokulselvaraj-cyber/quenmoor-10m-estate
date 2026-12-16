# Apac Reinsurance Quote

Underwriting authority limits apply to the apac reinsurance quote; amounts above the limit go to a referral queue.
The apac reinsurance quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 12 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| remarks | str | 120 |
| currency code | code | 3 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| country code | code | 2 |
| vessel name | str | 40 |

Owner: Finance team.
