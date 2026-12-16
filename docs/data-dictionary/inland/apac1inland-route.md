# Apac1Inland Route

The apac1inland route is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1inland route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| net amount | dec | 15 |
| created by | str | 12 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| expiry date | date | 8 |

Owner: Reinsurance team.
