# Baltic1Cargo Route

The nightly batch picks up open baltic1cargo route records and carries them into the bordereau extract.
Every change to a baltic1cargo route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 16 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| peril code | code | 4 |
| insured name | str | 60 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| port of loading | str | 5 |

Owner: Operations team.
