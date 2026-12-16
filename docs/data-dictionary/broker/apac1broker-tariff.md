# Apac1Broker Tariff

Finance reconciles the apac1broker tariff totals against the ledger at the end of each period.
The nightly batch picks up open apac1broker tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 12 |
| quantity | int | 9 |
| remarks | str | 120 |
| insured name | str | 60 |
| currency code | code | 3 |
| status code | code | 3 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Claims team.
