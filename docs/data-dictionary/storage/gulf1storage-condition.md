# Gulf1Storage Condition

Every change to a gulf1storage condition is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1storage condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 12 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| priority | int | 3 |
| peril code | code | 4 |
| status code | code | 3 |
| created ts | ts | 26 |

Owner: Claims team.
