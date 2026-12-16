# Amer1Fleet Container

Finance reconciles the amer1fleet container totals against the ledger at the end of each period.
Every change to a amer1fleet container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| remarks | str | 120 |
| priority | int | 3 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Underwriting team.
