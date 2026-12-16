# Baltic1Reinsurance Salvage

The baltic1reinsurance salvage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1reinsurance salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 12 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| expiry date | date | 8 |
| currency code | code | 3 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Operations team.
