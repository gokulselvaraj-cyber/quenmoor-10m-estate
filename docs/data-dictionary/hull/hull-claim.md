# Hull Claim

Every change to a hull claim is written to the audit table with the user id and a timestamp.
The hull claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| hull ref | str | 16 |
| peril code | code | 4 |
| contact email | str | 80 |
| priority | int | 3 |
| line count | int | 5 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |
| broker ref | str | 14 |

Owner: Operations team.
