# Levant2Marine Certificate

The nightly batch picks up open levant2marine certificate records and carries them into the bordereau extract.
The levant2marine certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| marine ref | str | 10 |
| line count | int | 5 |
| net amount | dec | 15 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| created ts | ts | 26 |

Owner: Finance team.
