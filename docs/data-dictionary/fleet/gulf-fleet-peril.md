# Gulf Fleet Peril

Finance reconciles the gulf fleet peril totals against the ledger at the end of each period.
Every change to a gulf fleet peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 10 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| container count | int | 5 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| created by | str | 12 |
| remarks | str | 120 |
| port of discharge | str | 5 |

Owner: Underwriting team.
