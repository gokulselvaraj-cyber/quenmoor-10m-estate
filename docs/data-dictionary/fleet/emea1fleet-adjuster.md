# Emea1Fleet Adjuster

The emea1fleet adjuster is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1fleet adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| peril code | code | 4 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| contact email | str | 80 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
