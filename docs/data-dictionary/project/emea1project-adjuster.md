# Emea1Project Adjuster

Underwriting authority limits apply to the emea1project adjuster; amounts above the limit go to a referral queue.
The emea1project adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| project ref | str | 10 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| quantity | int | 9 |
| status code | code | 3 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| container count | int | 5 |
| currency code | code | 3 |
| sum insured | dec | 15 |

Owner: Finance team.
