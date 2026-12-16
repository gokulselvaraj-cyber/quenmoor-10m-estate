# Iberia1Reinsurance Manifest

Finance reconciles the iberia1reinsurance manifest totals against the ledger at the end of each period.
Every change to a iberia1reinsurance manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 10 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| container count | int | 5 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| status code | code | 3 |

Owner: Finance team.
