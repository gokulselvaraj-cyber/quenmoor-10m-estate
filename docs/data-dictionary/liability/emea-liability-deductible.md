# Emea Liability Deductible

Underwriting authority limits apply to the emea liability deductible; amounts above the limit go to a referral queue.
The emea liability deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 12 |
| remarks | str | 120 |
| expiry date | date | 8 |
| priority | int | 3 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
