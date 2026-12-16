# Gulf Broker Premium

Every change to a gulf broker premium is written to the audit table with the user id and a timestamp.
The gulf broker premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 12 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| contact email | str | 80 |
| insured name | str | 60 |

Owner: Operations team.
