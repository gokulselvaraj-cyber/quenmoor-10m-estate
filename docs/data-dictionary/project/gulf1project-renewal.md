# Gulf1Project Renewal

Finance reconciles the gulf1project renewal totals against the ledger at the end of each period.
The nightly batch picks up open gulf1project renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 10 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| container count | int | 5 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| country code | code | 2 |
| port of loading | str | 5 |

Owner: Underwriting team.
