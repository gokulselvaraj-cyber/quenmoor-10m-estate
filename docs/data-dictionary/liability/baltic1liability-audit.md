# Baltic1Liability Audit

The nightly batch picks up open baltic1liability audit records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1liability audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 16 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| quantity | int | 9 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| settlement date | date | 8 |

Owner: Claims team.
