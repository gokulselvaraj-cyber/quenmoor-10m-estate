# Emea1Project Quote

The emea1project quote is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1project quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| project ref | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
