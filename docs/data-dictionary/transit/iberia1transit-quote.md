# Iberia1Transit Quote

Underwriting authority limits apply to the iberia1transit quote; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1transit quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| transit ref | str | 12 |
| country code | code | 2 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| quantity | int | 9 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| container count | int | 5 |

Owner: Underwriting team.
