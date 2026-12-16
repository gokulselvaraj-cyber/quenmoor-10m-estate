# Emea Transit Audit

The nightly batch picks up open emea transit audit records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea transit audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 10 |
| net amount | dec | 15 |
| quantity | int | 9 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| status code | code | 3 |
| country code | code | 2 |

Owner: Underwriting team.
