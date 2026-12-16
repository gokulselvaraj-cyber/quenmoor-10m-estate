# Gulf Storage Endorsement

The nightly batch picks up open gulf storage endorsement records and carries them into the bordereau extract.
Every change to a gulf storage endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 10 |
| line count | int | 5 |
| vessel name | str | 40 |
| quantity | int | 9 |
| net amount | dec | 15 |
| contact email | str | 80 |
| peril code | code | 4 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| created by | str | 12 |

Owner: Operations team.
