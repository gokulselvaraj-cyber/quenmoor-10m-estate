# Nordic1Broker Document

The nightly batch picks up open nordic1broker document records and carries them into the bordereau extract.
The nordic1broker document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 16 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| remarks | str | 120 |

Owner: Claims team.
