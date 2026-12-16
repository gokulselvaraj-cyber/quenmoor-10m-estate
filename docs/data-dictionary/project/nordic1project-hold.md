# Nordic1Project Hold

The nordic1project hold is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1project hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 16 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| priority | int | 3 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| surveyor ref | str | 12 |

Owner: Operations team.
