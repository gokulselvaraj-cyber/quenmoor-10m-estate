# Amer Inland Treaty

Finance reconciles the amer inland treaty totals against the ledger at the end of each period.
The nightly batch picks up open amer inland treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 16 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| remarks | str | 120 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| status code | code | 3 |

Owner: Finance team.
