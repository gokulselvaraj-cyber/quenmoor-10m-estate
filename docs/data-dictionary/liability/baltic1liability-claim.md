# Baltic1Liability Claim

The nightly batch picks up open baltic1liability claim records and carries them into the bordereau extract.
The nightly batch picks up open baltic1liability claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 10 |
| status code | code | 3 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| container count | int | 5 |

Owner: Operations team.
