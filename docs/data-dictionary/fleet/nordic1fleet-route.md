# Nordic1Fleet Route

The nightly batch picks up open nordic1fleet route records and carries them into the bordereau extract.
The nordic1fleet route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 16 |
| contact email | str | 80 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| remarks | str | 120 |
| priority | int | 3 |
| settlement date | date | 8 |
| quantity | int | 9 |
| created by | str | 12 |
| surveyor ref | str | 12 |

Owner: Operations team.
