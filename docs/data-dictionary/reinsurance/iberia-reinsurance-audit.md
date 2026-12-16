# Iberia Reinsurance Audit

Underwriting authority limits apply to the iberia reinsurance audit; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia reinsurance audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 10 |
| currency code | code | 3 |
| priority | int | 3 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| effective date | date | 8 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| line count | int | 5 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
