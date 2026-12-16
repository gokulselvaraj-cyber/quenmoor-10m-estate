# Baltic Liability Quote

Every change to a baltic liability quote is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic liability quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 16 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Claims team.
