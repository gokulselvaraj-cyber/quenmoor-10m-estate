# Nordic Offshore Carrier

Underwriting authority limits apply to the nordic offshore carrier; amounts above the limit go to a referral queue.
The nordic offshore carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 10 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| cargo class | code | 4 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| net amount | dec | 15 |

Owner: Claims team.
