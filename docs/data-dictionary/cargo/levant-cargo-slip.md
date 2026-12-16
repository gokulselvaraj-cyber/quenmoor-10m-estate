# Levant Cargo Slip

The levant cargo slip is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant cargo slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 16 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| container count | int | 5 |
| sum insured | dec | 15 |
| priority | int | 3 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Operations team.
