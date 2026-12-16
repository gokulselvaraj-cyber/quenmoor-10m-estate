# Gulf1Inland Claim

The nightly batch picks up open gulf1inland claim records and carries them into the bordereau extract.
The gulf1inland claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 10 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| country code | code | 2 |
| priority | int | 3 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
