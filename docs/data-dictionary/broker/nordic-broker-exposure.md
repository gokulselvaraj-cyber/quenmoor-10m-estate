# Nordic Broker Exposure

The nightly batch picks up open nordic broker exposure records and carries them into the bordereau extract.
Every change to a nordic broker exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 10 |
| tax amount | dec | 13 |
| container count | int | 5 |
| created ts | ts | 26 |
| insured name | str | 60 |
| cargo class | code | 4 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |

Owner: Claims team.
