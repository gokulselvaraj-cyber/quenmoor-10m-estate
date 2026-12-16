# Apac1Reinsurance Tariff

The nightly batch picks up open apac1reinsurance tariff records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1reinsurance tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 12 |
| priority | int | 3 |
| remarks | str | 120 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| currency code | code | 3 |
| insured name | str | 60 |

Owner: Underwriting team.
