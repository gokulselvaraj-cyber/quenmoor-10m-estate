# Amer Liability Slip

The amer liability slip is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer liability slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| effective date | date | 8 |
| status code | code | 3 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| line count | int | 5 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Operations team.
