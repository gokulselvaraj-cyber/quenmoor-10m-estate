# Nordic Project Accumulation

The nightly batch picks up open nordic project accumulation records and carries them into the bordereau extract.
The nightly batch picks up open nordic project accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 12 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| container count | int | 5 |
| country code | code | 2 |

Owner: Claims team.
