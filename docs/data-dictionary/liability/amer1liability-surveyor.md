# Amer1Liability Surveyor

The nightly batch picks up open amer1liability surveyor records and carries them into the bordereau extract.
The amer1liability surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 16 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| port of loading | str | 5 |

Owner: Underwriting team.
