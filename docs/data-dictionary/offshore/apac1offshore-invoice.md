# Apac1Offshore Invoice

Underwriting authority limits apply to the apac1offshore invoice; amounts above the limit go to a referral queue.
The apac1offshore invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 16 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| treaty ref | str | 12 |

Owner: Underwriting team.
