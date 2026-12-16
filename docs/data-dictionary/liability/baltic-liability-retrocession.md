# Baltic Liability Retrocession

The nightly batch picks up open baltic liability retrocession records and carries them into the bordereau extract.
The baltic liability retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 10 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| status code | code | 3 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |

Owner: Finance team.
