# Apac Fleet Route

The nightly batch picks up open apac fleet route records and carries them into the bordereau extract.
The apac fleet route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 10 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| remarks | str | 120 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| status code | code | 3 |

Owner: Underwriting team.
