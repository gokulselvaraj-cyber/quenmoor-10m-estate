# Gulf1Transit Document

Finance reconciles the gulf1transit document totals against the ledger at the end of each period.
Every change to a gulf1transit document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 12 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| container count | int | 5 |
| port of loading | str | 5 |
| line count | int | 5 |
| vessel name | str | 40 |

Owner: Underwriting team.
