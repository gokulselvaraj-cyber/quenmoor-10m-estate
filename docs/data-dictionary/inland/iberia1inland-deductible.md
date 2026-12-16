# Iberia1Inland Deductible

The nightly batch picks up open iberia1inland deductible records and carries them into the bordereau extract.
The iberia1inland deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| inland ref | str | 10 |
| settlement date | date | 8 |
| remarks | str | 120 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Claims team.
