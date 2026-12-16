# Baltic1Storage Warranty

Underwriting authority limits apply to the baltic1storage warranty; amounts above the limit go to a referral queue.
The baltic1storage warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| insured name | str | 60 |
| line count | int | 5 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |
| created by | str | 12 |

Owner: Underwriting team.
