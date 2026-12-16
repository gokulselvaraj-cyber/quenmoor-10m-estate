# Emea Offshore Surveyor

The emea offshore surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea offshore surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 10 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| line count | int | 5 |
| approved flag | bool | 1 |
| currency code | code | 3 |

Owner: Underwriting team.
