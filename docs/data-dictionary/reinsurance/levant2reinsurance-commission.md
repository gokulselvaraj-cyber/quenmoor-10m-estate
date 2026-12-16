# Levant2Reinsurance Commission

Finance reconciles the levant2reinsurance commission totals against the ledger at the end of each period.
Every change to a levant2reinsurance commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 16 |
| peril code | code | 4 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| container count | int | 5 |
| created by | str | 12 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
