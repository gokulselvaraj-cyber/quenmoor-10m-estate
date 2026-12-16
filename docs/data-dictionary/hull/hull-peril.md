# Hull Peril

The hull peril is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open hull peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| created ts | ts | 26 |
| priority | int | 3 |
| quantity | int | 9 |
| peril code | code | 4 |
| vessel name | str | 40 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |

Owner: Operations team.
