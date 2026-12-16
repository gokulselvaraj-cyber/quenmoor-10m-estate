# Levant Inland Renewal

The nightly batch picks up open levant inland renewal records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant inland renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 12 |
| line count | int | 5 |
| settlement date | date | 8 |
| created by | str | 12 |
| net amount | dec | 15 |
| remarks | str | 120 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
