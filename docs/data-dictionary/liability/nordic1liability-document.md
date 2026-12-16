# Nordic1Liability Document

The nordic1liability document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1liability document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| created by | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |

Owner: Operations team.
