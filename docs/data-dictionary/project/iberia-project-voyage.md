# Iberia Project Voyage

Finance reconciles the iberia project voyage totals against the ledger at the end of each period.
Every change to a iberia project voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 16 |
| lien flag | bool | 1 |
| line count | int | 5 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| settlement date | date | 8 |

Owner: Underwriting team.
