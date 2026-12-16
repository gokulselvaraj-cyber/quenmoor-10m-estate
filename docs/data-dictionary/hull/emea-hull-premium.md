# Emea Hull Premium

The emea hull premium is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea hull premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 16 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| quantity | int | 9 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| currency code | code | 3 |
| line count | int | 5 |
| net amount | dec | 15 |

Owner: Claims team.
