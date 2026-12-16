# Gulf Fleet Rate

Finance reconciles the gulf fleet rate totals against the ledger at the end of each period.
Every change to a gulf fleet rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 16 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| remarks | str | 120 |
| status code | code | 3 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| cargo class | code | 4 |

Owner: Claims team.
