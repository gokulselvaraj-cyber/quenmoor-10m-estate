# Apac Broker Audit

Underwriting authority limits apply to the apac broker audit; amounts above the limit go to a referral queue.
The nightly batch picks up open apac broker audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 16 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| country code | code | 2 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Finance team.
