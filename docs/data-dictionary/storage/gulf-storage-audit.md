# Gulf Storage Audit

Underwriting authority limits apply to the gulf storage audit; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf storage audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 12 |
| priority | int | 3 |
| contact email | str | 80 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| currency code | code | 3 |
| status code | code | 3 |
| cargo class | code | 4 |

Owner: Underwriting team.
