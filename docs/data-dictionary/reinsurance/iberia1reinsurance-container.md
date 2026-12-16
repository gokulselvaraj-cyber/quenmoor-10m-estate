# Iberia1Reinsurance Container

The nightly batch picks up open iberia1reinsurance container records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1reinsurance container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 12 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
