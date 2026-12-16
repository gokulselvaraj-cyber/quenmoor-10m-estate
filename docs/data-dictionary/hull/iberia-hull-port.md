# Iberia Hull Port

Finance reconciles the iberia hull port totals against the ledger at the end of each period.
The nightly batch picks up open iberia hull port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 10 |
| currency code | code | 3 |
| contact email | str | 80 |
| country code | code | 2 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| container count | int | 5 |
| sum insured | dec | 15 |
| created ts | ts | 26 |

Owner: Claims team.
