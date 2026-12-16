# Emea2Cargo Bordereau

The emea2cargo bordereau is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2cargo bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 12 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| status code | code | 3 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| net amount | dec | 15 |

Owner: Finance team.
