# Amer Cargo Excess

The amer cargo excess is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer cargo excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 12 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| status code | code | 3 |
| container count | int | 5 |
| quantity | int | 9 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| line count | int | 5 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Operations team.
