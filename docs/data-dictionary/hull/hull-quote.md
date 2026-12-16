# Hull Quote

Every change to a hull quote is written to the audit table with the user id and a timestamp.
Every change to a hull quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 12 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| status code | code | 3 |
| tax amount | dec | 13 |
| vessel name | str | 40 |

Owner: Operations team.
