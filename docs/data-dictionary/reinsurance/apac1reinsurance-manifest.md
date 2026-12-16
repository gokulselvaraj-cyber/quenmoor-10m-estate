# Apac1Reinsurance Manifest

The nightly batch picks up open apac1reinsurance manifest records and carries them into the bordereau extract.
Finance reconciles the apac1reinsurance manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 10 |
| effective date | date | 8 |
| country code | code | 2 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| status code | code | 3 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| broker ref | str | 14 |

Owner: Claims team.
