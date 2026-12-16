# Nordic1Offshore Document

Every change to a nordic1offshore document is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1offshore document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| offshore ref | str | 12 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| quantity | int | 9 |
| status code | code | 3 |
| effective date | date | 8 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Finance team.
