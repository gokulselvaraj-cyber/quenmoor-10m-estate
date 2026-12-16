# Broker Claim

The broker claim is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the broker claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 10 |
| status code | code | 3 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| vessel name | str | 40 |
| effective date | date | 8 |
| peril code | code | 4 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| quantity | int | 9 |

Owner: Reinsurance team.
