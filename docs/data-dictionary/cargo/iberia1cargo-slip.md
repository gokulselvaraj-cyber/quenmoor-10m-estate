# Iberia1Cargo Slip

The iberia1cargo slip is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1cargo slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 12 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| status code | code | 3 |
| created by | str | 12 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Finance team.
