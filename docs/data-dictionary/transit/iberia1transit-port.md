# Iberia1Transit Port

The nightly batch picks up open iberia1transit port records and carries them into the bordereau extract.
Every change to a iberia1transit port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| transit ref | str | 12 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| created by | str | 12 |

Owner: Operations team.
