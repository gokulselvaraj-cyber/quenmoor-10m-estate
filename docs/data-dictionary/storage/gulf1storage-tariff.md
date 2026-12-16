# Gulf1Storage Tariff

The nightly batch picks up open gulf1storage tariff records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1storage tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 16 |
| port of discharge | str | 5 |
| line count | int | 5 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| container count | int | 5 |

Owner: Finance team.
