# Iberia Transit Document

The nightly batch picks up open iberia transit document records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia transit document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 16 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| quantity | int | 9 |
| country code | code | 2 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| voyage ref | str | 16 |

Owner: Operations team.
