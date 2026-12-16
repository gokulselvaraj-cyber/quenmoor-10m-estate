# Gulf Storage Bordereau

Every change to a gulf storage bordereau is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf storage bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 16 |
| status code | code | 3 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| quantity | int | 9 |
| gross amount | dec | 15 |

Owner: Finance team.
