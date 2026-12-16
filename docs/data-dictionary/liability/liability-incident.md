# Liability Incident

The liability incident is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the liability incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| liability ref | str | 10 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| created by | str | 12 |
| currency code | code | 3 |
| priority | int | 3 |
| net amount | dec | 15 |

Owner: Reinsurance team.
