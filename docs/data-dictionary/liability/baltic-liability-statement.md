# Baltic Liability Statement

The baltic liability statement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic liability statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| line count | int | 5 |
| deductible amount | dec | 15 |

Owner: Operations team.
