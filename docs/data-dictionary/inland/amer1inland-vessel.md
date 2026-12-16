# Amer1Inland Vessel

The amer1inland vessel is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1inland vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 12 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Finance team.
