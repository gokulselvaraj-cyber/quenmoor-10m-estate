# Emea Broker Allocation

The emea broker allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea broker allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| created by | str | 12 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| country code | code | 2 |
| priority | int | 3 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
