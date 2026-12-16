# Nordic1Cargo Clause

The nordic1cargo clause is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1cargo clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 10 |
| expiry date | date | 8 |
| effective date | date | 8 |
| container count | int | 5 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| currency code | code | 3 |

Owner: Claims team.
