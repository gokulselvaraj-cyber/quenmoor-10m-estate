# Gulf Inland Payment

Every change to a gulf inland payment is written to the audit table with the user id and a timestamp.
The gulf inland payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 16 |
| settlement date | date | 8 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| container count | int | 5 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Underwriting team.
