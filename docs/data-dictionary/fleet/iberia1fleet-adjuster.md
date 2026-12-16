# Iberia1Fleet Adjuster

The iberia1fleet adjuster is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1fleet adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| fleet ref | str | 16 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| port of loading | str | 5 |
| contact email | str | 80 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
