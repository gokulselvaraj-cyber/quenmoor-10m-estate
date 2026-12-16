# Reinsurance Certificate

Finance reconciles the reinsurance certificate totals against the ledger at the end of each period.
Every change to a reinsurance certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 10 |
| line count | int | 5 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| priority | int | 3 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Operations team.
