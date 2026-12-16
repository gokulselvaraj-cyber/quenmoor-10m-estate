# Emea1Hull Carrier

Every change to a emea1hull carrier is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1hull carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 12 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| created by | str | 12 |
| gross amount | dec | 15 |
| vessel name | str | 40 |

Owner: Operations team.
