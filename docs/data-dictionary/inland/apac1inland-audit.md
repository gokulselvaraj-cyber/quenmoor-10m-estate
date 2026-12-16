# Apac1Inland Audit

The apac1inland audit is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1inland audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 10 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |

Owner: Claims team.
