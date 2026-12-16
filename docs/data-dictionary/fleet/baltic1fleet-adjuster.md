# Baltic1Fleet Adjuster

The nightly batch picks up open baltic1fleet adjuster records and carries them into the bordereau extract.
The baltic1fleet adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| fleet ref | str | 16 |
| expiry date | date | 8 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
