# Emea2Inland Coverage

The nightly batch picks up open emea2inland coverage records and carries them into the bordereau extract.
The emea2inland coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| inland ref | str | 12 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| port of loading | str | 5 |

Owner: Operations team.
