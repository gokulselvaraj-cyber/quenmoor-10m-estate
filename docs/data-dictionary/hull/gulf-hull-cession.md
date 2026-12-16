# Gulf Hull Cession

The nightly batch picks up open gulf hull cession records and carries them into the bordereau extract.
The gulf hull cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 10 |
| expiry date | date | 8 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| container count | int | 5 |
| quantity | int | 9 |

Owner: Underwriting team.
