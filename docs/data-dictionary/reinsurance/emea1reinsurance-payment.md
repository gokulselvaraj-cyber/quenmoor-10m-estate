# Emea1Reinsurance Payment

The nightly batch picks up open emea1reinsurance payment records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1reinsurance payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 16 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| status code | code | 3 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| settlement date | date | 8 |

Owner: Operations team.
