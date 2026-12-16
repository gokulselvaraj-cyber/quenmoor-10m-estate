# Amer Cargo Invoice

Every change to a amer cargo invoice is written to the audit table with the user id and a timestamp.
Finance reconciles the amer cargo invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 10 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| created by | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |
| container count | int | 5 |
| port of loading | str | 5 |
| status code | code | 3 |

Owner: Finance team.
