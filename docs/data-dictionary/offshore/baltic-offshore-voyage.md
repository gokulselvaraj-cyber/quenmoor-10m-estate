# Baltic Offshore Voyage

Finance reconciles the baltic offshore voyage totals against the ledger at the end of each period.
Every change to a baltic offshore voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 12 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |

Owner: Finance team.
