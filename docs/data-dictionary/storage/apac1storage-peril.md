# Apac1Storage Peril

Finance reconciles the apac1storage peril totals against the ledger at the end of each period.
The nightly batch picks up open apac1storage peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 16 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| currency code | code | 3 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| port of loading | str | 5 |

Owner: Claims team.
