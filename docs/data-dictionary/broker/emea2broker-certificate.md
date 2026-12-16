# Emea2Broker Certificate

Finance reconciles the emea2broker certificate totals against the ledger at the end of each period.
Every change to a emea2broker certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 10 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| line count | int | 5 |
| status code | code | 3 |
| country code | code | 2 |
| approved flag | bool | 1 |
| priority | int | 3 |

Owner: Claims team.
