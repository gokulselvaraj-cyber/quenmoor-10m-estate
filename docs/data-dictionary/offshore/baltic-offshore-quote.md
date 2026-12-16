# Baltic Offshore Quote

Every change to a baltic offshore quote is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic offshore quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| created by | str | 12 |
| priority | int | 3 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| settlement date | date | 8 |

Owner: Operations team.
