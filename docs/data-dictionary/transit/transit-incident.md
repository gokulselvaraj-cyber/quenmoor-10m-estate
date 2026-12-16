# Transit Incident

Finance reconciles the transit incident totals against the ledger at the end of each period.
The nightly batch picks up open transit incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 12 |
| vessel name | str | 40 |
| status code | code | 3 |
| contact email | str | 80 |
| broker ref | str | 14 |
| container count | int | 5 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Finance team.
