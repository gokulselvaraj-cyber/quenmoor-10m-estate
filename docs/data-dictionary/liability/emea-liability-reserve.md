# Emea Liability Reserve

Underwriting authority limits apply to the emea liability reserve; amounts above the limit go to a referral queue.
The emea liability reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| effective date | date | 8 |
| cargo class | code | 4 |
| priority | int | 3 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| settlement date | date | 8 |

Owner: Claims team.
