# Iberia Offshore Exclusion

Every change to a iberia offshore exclusion is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia offshore exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 10 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| status code | code | 3 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| peril code | code | 4 |
| line count | int | 5 |

Owner: Underwriting team.
