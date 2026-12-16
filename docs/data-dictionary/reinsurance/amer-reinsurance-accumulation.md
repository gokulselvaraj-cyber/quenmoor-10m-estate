# Amer Reinsurance Accumulation

The nightly batch picks up open amer reinsurance accumulation records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer reinsurance accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 10 |
| line count | int | 5 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| country code | code | 2 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| remarks | str | 120 |

Owner: Operations team.
