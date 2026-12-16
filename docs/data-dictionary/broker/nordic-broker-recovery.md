# Nordic Broker Recovery

Every change to a nordic broker recovery is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic broker recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 16 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| line count | int | 5 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Finance team.
