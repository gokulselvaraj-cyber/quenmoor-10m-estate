# Iberia1Project Depot

The nightly batch picks up open iberia1project depot records and carries them into the bordereau extract.
Every change to a iberia1project depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| project ref | str | 16 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| created by | str | 12 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| priority | int | 3 |

Owner: Operations team.
