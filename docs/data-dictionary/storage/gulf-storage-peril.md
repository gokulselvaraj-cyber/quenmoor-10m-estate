# Gulf Storage Peril

The nightly batch picks up open gulf storage peril records and carries them into the bordereau extract.
Every change to a gulf storage peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 10 |
| status code | code | 3 |
| remarks | str | 120 |
| created ts | ts | 26 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| effective date | date | 8 |
| tax amount | dec | 13 |

Owner: Finance team.
