# Emea2Inland Journal

The emea2inland journal is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2inland journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 12 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Underwriting team.
