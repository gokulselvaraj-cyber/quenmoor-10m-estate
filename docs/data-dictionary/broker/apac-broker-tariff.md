# Apac Broker Tariff

Every change to a apac broker tariff is written to the audit table with the user id and a timestamp.
Every change to a apac broker tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 12 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| country code | code | 2 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| contact email | str | 80 |
| status code | code | 3 |
| surveyor ref | str | 12 |

Owner: Finance team.
