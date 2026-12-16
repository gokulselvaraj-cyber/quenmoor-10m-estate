# Emea1Inland Route

The emea1inland route is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1inland route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 16 |
| net amount | dec | 15 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |

Owner: Claims team.
