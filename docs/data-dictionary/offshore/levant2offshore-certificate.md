# Levant2Offshore Certificate

Finance reconciles the levant2offshore certificate totals against the ledger at the end of each period.
Every change to a levant2offshore certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| offshore ref | str | 12 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| peril code | code | 4 |
| updated ts | ts | 26 |

Owner: Underwriting team.
