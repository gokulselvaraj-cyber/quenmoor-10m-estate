# Gulf1Hull Peril

Every change to a gulf1hull peril is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1hull peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 12 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| priority | int | 3 |
| container count | int | 5 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| vessel name | str | 40 |

Owner: Finance team.
