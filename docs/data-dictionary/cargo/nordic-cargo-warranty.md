# Nordic Cargo Warranty

The nordic cargo warranty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic cargo warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 12 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| priority | int | 3 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| remarks | str | 120 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |

Owner: Underwriting team.
