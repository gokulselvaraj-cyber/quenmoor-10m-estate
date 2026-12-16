# Nordic1Liability Slip

Every change to a nordic1liability slip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1liability slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 12 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| expiry date | date | 8 |
| container count | int | 5 |
| peril code | code | 4 |
| priority | int | 3 |

Owner: Finance team.
