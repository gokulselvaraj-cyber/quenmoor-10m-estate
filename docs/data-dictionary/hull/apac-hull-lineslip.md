# Apac Hull Lineslip

Finance reconciles the apac hull lineslip totals against the ledger at the end of each period.
The nightly batch picks up open apac hull lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 12 |
| vessel name | str | 40 |
| priority | int | 3 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| status code | code | 3 |
| country code | code | 2 |
| effective date | date | 8 |
| voyage ref | str | 16 |

Owner: Finance team.
