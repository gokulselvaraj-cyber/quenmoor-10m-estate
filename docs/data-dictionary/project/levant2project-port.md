# Levant2Project Port

Every change to a levant2project port is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2project port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 16 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
