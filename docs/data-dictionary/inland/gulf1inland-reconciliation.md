# Gulf1Inland Reconciliation

The nightly batch picks up open gulf1inland reconciliation records and carries them into the bordereau extract.
The gulf1inland reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 12 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| currency code | code | 3 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Operations team.
