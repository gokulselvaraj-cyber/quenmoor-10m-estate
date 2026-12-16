# Nordic Broker Condition

The nightly batch picks up open nordic broker condition records and carries them into the bordereau extract.
The nightly batch picks up open nordic broker condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 10 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| country code | code | 2 |
| quantity | int | 9 |
| expiry date | date | 8 |
| priority | int | 3 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| currency code | code | 3 |

Owner: Finance team.
