# Baltic Hull Quote

Every change to a baltic hull quote is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic hull quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 16 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| port of discharge | str | 5 |
| line count | int | 5 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |

Owner: Operations team.
