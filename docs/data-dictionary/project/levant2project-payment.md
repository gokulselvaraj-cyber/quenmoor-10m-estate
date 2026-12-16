# Levant2Project Payment

The levant2project payment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2project payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 16 |
| created by | str | 12 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| contact email | str | 80 |

Owner: Claims team.
