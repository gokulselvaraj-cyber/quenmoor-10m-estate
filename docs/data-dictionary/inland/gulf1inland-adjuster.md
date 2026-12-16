# Gulf1Inland Adjuster

The gulf1inland adjuster is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1inland adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 12 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |
| insured name | str | 60 |

Owner: Claims team.
