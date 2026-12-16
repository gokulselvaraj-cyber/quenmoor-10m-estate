# Amer Marine Quote

The amer marine quote is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer marine quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| marine ref | str | 12 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| net amount | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| container count | int | 5 |
| created by | str | 12 |
| line count | int | 5 |

Owner: Underwriting team.
