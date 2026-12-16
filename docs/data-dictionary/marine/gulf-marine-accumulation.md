# Gulf Marine Accumulation

The nightly batch picks up open gulf marine accumulation records and carries them into the bordereau extract.
Every change to a gulf marine accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| marine ref | str | 10 |
| created ts | ts | 26 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| country code | code | 2 |
| peril code | code | 4 |
| priority | int | 3 |
| gross weight kg | dec | 11 |

Owner: Finance team.
