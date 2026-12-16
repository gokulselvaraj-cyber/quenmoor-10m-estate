# Gulf Inland Audit

The nightly batch picks up open gulf inland audit records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf inland audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 10 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| contact email | str | 80 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Finance team.
