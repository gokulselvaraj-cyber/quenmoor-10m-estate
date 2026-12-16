# Gulf1Fleet Adjuster

The nightly batch picks up open gulf1fleet adjuster records and carries them into the bordereau extract.
The gulf1fleet adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| fleet ref | str | 10 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| rate pct | dec | 7 |

Owner: Claims team.
