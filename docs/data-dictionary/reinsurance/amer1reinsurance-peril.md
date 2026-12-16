# Amer1Reinsurance Peril

The nightly batch picks up open amer1reinsurance peril records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1reinsurance peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 16 |
| line count | int | 5 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| container count | int | 5 |
| remarks | str | 120 |
| created by | str | 12 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
