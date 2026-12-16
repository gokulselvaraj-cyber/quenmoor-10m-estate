# Baltic1Cargo Slip

Every change to a baltic1cargo slip is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1cargo slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| country code | code | 2 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| lien flag | bool | 1 |

Owner: Underwriting team.
