# Fleet Quote

The nightly batch picks up open fleet quote records and carries them into the bordereau extract.
Every change to a fleet quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Operations team.
