# Iberia1Fleet Policy

The nightly batch picks up open iberia1fleet policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1fleet policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| fleet ref | str | 12 |
| country code | code | 2 |
| status code | code | 3 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| priority | int | 3 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |

Owner: Reinsurance team.
