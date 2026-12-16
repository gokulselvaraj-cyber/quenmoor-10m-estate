# Nordic1Storage Limit

The nordic1storage limit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1storage limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 10 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |

Owner: Finance team.
