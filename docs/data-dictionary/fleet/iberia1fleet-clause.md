# Iberia1Fleet Clause

The iberia1fleet clause is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1fleet clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 10 |
| updated ts | ts | 26 |
| status code | code | 3 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| peril code | code | 4 |
| approved flag | bool | 1 |

Owner: Claims team.
